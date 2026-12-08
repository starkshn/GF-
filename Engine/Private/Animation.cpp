#include "Animation.h"

#pragma push_macro("new")
#undef new
#include "assimp/anim.h"
#pragma pop_macro("new")
#include "Bone.h"
#include "Model.h"
#include "Channel.h"
#include "GlobalFuncs.h"

Animation::Animation()
    :
    BaseObject()
{
}

Animation::Animation(const Animation& Prototype)
    :
    numChannels(Prototype.numChannels),
    channels(Prototype.channels), // 채널 얕은 복사?
    duration(Prototype.duration),
    tickPerSecond(Prototype.tickPerSecond),
    curTrackPosition(Prototype.curTrackPosition),
    curKeyFrameIndices(Prototype.curKeyFrameIndices),
    playType(Prototype.playType),
    isAnimationPlaying(Prototype.isAnimationPlaying),
    replayDuration(Prototype.replayDuration),
    replayTickPerSecond(Prototype.replayTickPerSecond),
    useless(Prototype.useless)
{

    strcpy_s(name, Prototype.name);
}

HRESULT Animation::Initialize(const aiAnimation* pAIAnimation, const Model* pModel)
{
    strcpy_s(name, pAIAnimation->mName.data);

    duration = static_cast<_float>(pAIAnimation->mDuration);                     // 현재 이 애니매이션 재생 거리(시간)
    tickPerSecond = static_cast<_float>(pAIAnimation->mTicksPerSecond);          // 현재 이 애니매이션이 재생하는 속도(한 Tick당 속도를 의미한다)
    numChannels = pAIAnimation->mNumChannels;                                    // 현재 이 애니매이션이 컨트롤 해야하는(가지고 있는) 뼈(Channel)들의 개수

    curKeyFrameIndices.resize(numChannels);                                // 채널의 개수만큼 resize해준다.

    // 채널의 개수만큼 CChannel(뼈)들을 만들어준다.
    for (_uint i = 0; i < numChannels; i++)
    {
        auto pChannel = Channel::Create(pAIAnimation->mChannels[i], pModel);
        if (nullptr == pChannel)
            return E_FAIL;

        channels.push_back(pChannel);
    }
    return S_OK;
}

HRESULT Animation::Initialize(AI_ANIMATION_INFO AnimInfo)
{
    strcpy_s(name, AnimInfo.szAnimName);

    duration = AnimInfo.fDuration;
    tickPerSecond = AnimInfo.fTickPerSecond;
    numChannels = AnimInfo.iNumChannels;
    curKeyFrameIndices.resize(numChannels);

    return S_OK;
}

_bool Animation::UpdateTransformationMatrices(const vector<unique_ptr<Bone>>& Bones, _bool isLoop, _float fTimeDelta)
{
    const _float prevTrackPosition = curTrackPosition;
    const _float playbackSpeed = playType == REPLAY_WHEN_PLAY ? 3.f : 1.f;
    const _float eventTrackPosition = min(duration, prevTrackPosition + tickPerSecond * fTimeDelta * playbackSpeed);

    switch (playType)
    {
    case Engine::Animation::ONCE:
    {
        isAnimationPlaying = UpdateOnceAnimation(fTimeDelta);
    }
        break;
    case Engine::Animation::LOOP:
    {
        isAnimationPlaying = UpdateLoopAnimation(fTimeDelta);
    }
        break;
    case Engine::Animation::REPLAY_WHEN_PLAY:
    {
        isAnimationPlaying = UpdateReplayAnimation(fTimeDelta);

        if (!isAnimationPlaying) // 재생이 끝났다면
            playType = Animation::ONCE;
    }
        break;
    default:
        break;
    }

    alertPointName = UpdateAlertPoints(prevTrackPosition, eventTrackPosition);
    alertPointSoundName = UpdateAlertPointSounds(prevTrackPosition, eventTrackPosition);

    for (_uint i = 0; i < numChannels; ++i)
        channels[i]->UpdateTransformationMatrix(curTrackPosition, &curKeyFrameIndices[i], Bones);

    return isAnimationPlaying;
}

// 보간이 끝났다면 false, 보간중이라면 true를 반환
_bool Animation::UpdateTransformationMatricesInterpolate(const vector<unique_ptr<Bone>>& Bones, Animation* pTergetAnim, _float fTimeDelta, _bool bIsPlayer)
{
    curInterpolateTrackPosition += tickPerSecond * fTimeDelta;

    alertPointName = "NONE";
    alertPointSoundName = "NONE";



    if (curInterpolateTrackPosition >= interpolateTime)
    {
        if (bIsPlayer)
        {
            curInterpolateTrackPosition = interpolateTime;

            if (false == strcmp(pTergetAnim->GetAnimationName().c_str(), "IDLE"))
            {
                _float fScondKeyPosition = pTergetAnim->GetChannelVector().front()->GetSecondKeyFrame().vKeyFramePosition;
                _float fNextPlayTrackPosition = fScondKeyPosition - curInterpolateTrackPosition;
                pTergetAnim->SetCurTrackPosition(fNextPlayTrackPosition + curInterpolateTrackPosition);
                ResetTrackPosition();
            }
            else if (false == strcmp(pTergetAnim->GetAnimationName().c_str(), "WALK"))
            {
                _float fScondKeyPosition = pTergetAnim->GetChannelVector().front()->GetSecondKeyFrame().vKeyFramePosition;
                _float fNextPlayTrackPosition = fScondKeyPosition - curInterpolateTrackPosition;

                pTergetAnim->SetCurTrackPosition(curInterpolateTrackPosition + 0.15f);
                ResetTrackPosition();
            }
            else if (false == strcmp(pTergetAnim->GetAnimationName().c_str(), "PUT"))
            {
                ResetTrackPosition();
                pTergetAnim->SetCurTrackPosition(curInterpolateTrackPosition);
            }
        }
        else
        {
            pTergetAnim->ResetKeyFrameIndices();
            pTergetAnim->ResetTrackPosition();
            pTergetAnim->SetCurTrackPosition(curInterpolateTrackPosition);
        }

        curInterpolateTrackPosition = 0.f;
        return false;
    }

    vector<shared_ptr<Channel>>& vecTargetChannels = pTergetAnim->GetChannelVector();
    for (_uint i = 0; i < channels.size(); ++i)
    {
        _int iSrcBoneIndex = channels[i]->GetBoneIndex();

        for (const auto& pCH : vecTargetChannels)
        {
            if (pCH->GetBoneIndex() == iSrcBoneIndex)
            {
                KEYFRAME TargetKeyFrame = {};

                if (bIsPlayer)
                {
                    if ((false == strcmp(pTergetAnim->GetAnimationName().c_str(), "IDLE")) || (false == strcmp(pTergetAnim->GetAnimationName().c_str(), "WALK")) || (false == strcmp(pTergetAnim->GetAnimationName().c_str(), "PUT")))
                        TargetKeyFrame = pCH->GetSecondKeyFrame();
                    else
                        TargetKeyFrame = pCH->GetFirstKeyFrame();
                }
                else
                    TargetKeyFrame = pCH->GetFirstKeyFrame();

                channels[i]->UpdateTransformationMatrix(curInterpolateTrackPosition, interpolateTime, &curKeyFrameIndices[i], TargetKeyFrame, Bones);
                break;
            }
        }
    }


    return true;
}

// 처음으로 되돌린다.
_bool Animation::UpdateTransformationMatricesInterpolateWithSameAnim(const vector<unique_ptr<Bone>>& Bones, Animation* pTergetAnim, _float fTimeDelta, _bool bIsPlayer)
{
    curTrackPosition -= tickPerSecond * fTimeDelta * fireInterPolationSP;

    if (curTrackPosition >= 0.f)
    {
        for (_uint i = 0; i < numChannels; ++i)
            channels[i]->UpdateTransformationMatrix(curTrackPosition, &curKeyFrameIndices[i], Bones);

        return true;
    }
    else
    {
        curTrackPosition = 0.f;
        return false;
    }
}

// Update가 끝났다면 false, Update중이라면 true를 반환
_bool Animation::UpdateOnceAnimation(_float fTimeDelta)
{
    curTrackPosition += tickPerSecond * fTimeDelta;

    /*if (m_strAnimationName == "FIRE" && m_strFire == "1004")
    {
        if (m_fCurrentTrackPosition >= 0.15f)
            return false;
    }*/

    if (curTrackPosition >= duration)
    {
        curTrackPosition = duration;
        return false;
    }

    return true;
}

// Update가 끝났다면 false, Update중이라면 true를 반환
_bool Animation::UpdateLoopAnimation(_float fTimeDelta)
{
    curTrackPosition += tickPerSecond * fTimeDelta;

    if (curTrackPosition >= duration)
    {
        // m_fCurrentTrackPosition = 0.f;
        ResetAnimation();
        return false;
    }

    return true;
}

// Update가 끝났다면 false, Update중이라면 true를 반환
_bool Animation::UpdateReplayAnimation(_float fTimeDelta)
{
    curTrackPosition += tickPerSecond * fTimeDelta * 3.f;

    if (curTrackPosition >= duration)
    {
        curTrackPosition = 0.f;
        return false;
    }

    return true;
}

string Animation::UpdateAlertPoints(_float prevTrackPosition, _float eventTrackPosition)
{
    if (0 == alertPoints.size())
        return "NONE";

    auto iter = find_if(alertPoints.begin(), alertPoints.end(), [&](const pair<string, _float>& pair)
        {
            if (eventTrackPosition > prevTrackPosition && pair.second <= eventTrackPosition && (pair.second > prevTrackPosition || (prevTrackPosition == 0.f && pair.second == 0.f)))
                return true;
            return false;
        });

    if (iter != alertPoints.end())
        return iter->first;
    return "NONE";
}

string Animation::UpdateAlertPointSounds(_float prevTrackPosition, _float eventTrackPosition)
{
    if (0 == alertPointSounds.size())
        return "NONE";

    auto iter = find_if(alertPointSounds.begin(), alertPointSounds.end(), [&](const pair<string, _float>& pair)
        {
            if (eventTrackPosition > prevTrackPosition && pair.second <= eventTrackPosition && (pair.second > prevTrackPosition || (prevTrackPosition == 0.f && pair.second == 0.f)))
                return true;
            return false;
        });

    if (iter != alertPointSounds.end())
        return iter->first;
    return "NONE";
}

void Animation::ResetKeyFrameIndices()
{
    for (_uint i = 0; i < numChannels; ++i)
        curKeyFrameIndices[i] = 0;
}

void Animation::ResetAnimation()
{
    curTrackPosition = 0.f;

    ResetKeyFrameIndices();
}

unique_ptr<Animation> Animation::Create(const aiAnimation* pAIAnimation, const Model* pModel)
{
    auto pInstance = make_unique<Animation>();

    if (FAILED(pInstance->Initialize(pAIAnimation, pModel)))
    {
        SHOW_ERROR_MESSAGE("Failed to Created : CAnimation");
        return nullptr;
    }
    return pInstance;
}

unique_ptr<Animation> Animation::Create(AI_ANIMATION_INFO AnimInfo)
{
    auto pInstance = make_unique<Animation>();

    if (FAILED(pInstance->Initialize(AnimInfo)))
    {
        SHOW_ERROR_MESSAGE("Failed to Created : CAnimation");
        return nullptr;
    }
    return pInstance;
}

unique_ptr<Animation> Animation::Clone()
{
    return make_unique<Animation>(*this);
}

Animation::~Animation() = default;
