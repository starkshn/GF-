#pragma once

struct aiAnimation;
#include "BaseObject.h"


// 1. 이 애니매이션은(IDLE, ATT etc..)이 컨트롤 해야하는 뼈(Channel)의 정보를 가진다.

namespace Engine
{

	class Model;
	class Bone;
	class Channel;

	class Animation final : public BaseObject
	{
	public:
		enum PLAY_TYPE { ONCE, LOOP, REPLAY_WHEN_PLAY, REPLAY};
		Animation();
		Animation(const Animation& Prototype);
		~Animation() override;
		static unique_ptr<Animation>	Create(const aiAnimation* pAIAnimations, const Model* pModel);
		static unique_ptr<Animation>	Create(AI_ANIMATION_INFO AnimInfo);
		virtual unique_ptr<Animation>	Clone();
		HRESULT							Initialize(const aiAnimation* pAIAnimation, const Model* pModel);
		HRESULT							Initialize(AI_ANIMATION_INFO AnimInfo);
		_bool							UpdateTransformationMatrices(const vector<unique_ptr<Bone>>& Bones, _bool isLoop, _float fTimeDelta);
		_bool							UpdateTransformationMatricesInterpolate(const vector<unique_ptr<Bone>>& Bones, Animation* pTergetAnim, _float fTimeDelta, _bool bIsPlayer = false);
		_bool							UpdateTransformationMatricesInterpolateWithSameAnim(const vector<unique_ptr<Bone>>& Bones, Animation* pTergetAnim, _float fTimeDelta, _bool bIsPlayer = false);
		void							InsertAlertPoint(string strAlertKey, _float fAlertTime)
		{
			alertPoints.insert({ strAlertKey, fAlertTime });
		}
		void							InsertAlertPointSound(string strAlertKey, _float fAlertTime)
		{
			alertPointSounds.insert({ strAlertKey, fAlertTime });
		}
		// TrackPositon을 0으로, 모든 채널들의 KeyFrameIndex들을 0으로 설정. (리셋한다)
		void							ResetAnimation();
		void							ResetTrackPosition() { curTrackPosition = 0.f; }
		void							AddKeyFrameIndices(_uint val) { curKeyFrameIndices.push_back(val); }
		void							SetInterpolationTime(_float fInterpolationTime) { interpolateTime = fInterpolationTime; }
		void							SetPlayType(PLAY_TYPE eType) { playType = eType; }
		void							SetUselessAnim() { useless = true; }
		void							SetAnimName(string strName) { animationName = strName; }
		void							SetCurTrackPosition(_float fTrackPosition) { curTrackPosition = fTrackPosition; }
		void							SetFireName(string strName) { fire = strName; }
		void							SetFireInterpolationSP(_float fSP) { fireInterPolationSP = fSP; }
		_float							GetDurationSeconds() const { return tickPerSecond > 0.f ? duration / tickPerSecond : 0.f; }
		_float							GetCurTimeSeconds() const { return tickPerSecond > 0.f ? curTrackPosition / tickPerSecond : 0.f; }
		_float							GetTicksPerSecond() const { return tickPerSecond; }
		string							GetAnimationName() { return animationName; }
		vector<shared_ptr<Channel>>&	GetChannelVector() { return channels; }
		vector<_uint>&					GetKeyframeIndices() { return curKeyFrameIndices; }
		string							GetAlertPointName()  { return alertPointName; }
		_bool							IsUseless() { return useless; }
		_bool							IsAnimationPlaying()
		{
			return isAnimationPlaying;
		}
		string							GetAlertPointSoundName() { return alertPointSoundName; }

	private:
		_bool							UpdateOnceAnimation(_float fTimeDelta);
		_bool							UpdateLoopAnimation(_float fTimeDelta);
		_bool							UpdateReplayAnimation(_float fTimeDelta);
		string							UpdateAlertPoints(_float prevTrackPosition, _float eventTrackPosition);
		string							UpdateAlertPointSounds(_float prevTrackPosition, _float eventTrackPosition);
		void							ResetKeyFrameIndices();
		_char							name[MAX_PATH] = {};
		_uint							numChannels = {};
		vector<shared_ptr<Channel>>		channels;
		_float							duration = {};
		_float							tickPerSecond = {};
		_float							prevTickPerSecond = {};
		_float							curTrackPosition = {};
		vector<_uint>					curKeyFrameIndices;		// CAnimation을 깊은 복사 할 것이기 때문에 애니매이션이 가지고 있는 Channel들을 각각 다른 Animation객체에서 관리를 위해 Channel별 KeyFrameIndex들을 애니매이션이 관리해준다.
		PLAY_TYPE						playType = PLAY_TYPE::ONCE;
		_bool							isAnimationPlaying = false;
		const _float					replayDuration = 0.5f;		// 현재 애니매이션 반복 재생시 duration
		const _float					replayTickPerSecond = 2.f;	// 현재 애니매이션 반복 재생시 TickPerSecond
		_float							interpolateTime = 0.2f;
		_float							curInterpolateTrackPosition = 0.f;
		string							animationName;
		map<string, _float>				alertPoints;
		string							alertPointName = "NONE";
		map<string, _float>				alertPointSounds;
		string							alertPointSoundName = "NONE";
		_bool							useless = false;
		string							fire = "NONE";
		_float							fireInterPolationSP = 1.f;
	};

}
