#pragma once
#include "BaseObject.h"


// 1. 이 뼈가 소속된 애니매이션을 표현하기 위해서는 뼈는 어떤 상태(Key Frame)(행렬)들을 가지는가? 에 대한 정보를 가진다.
// 2. 현재 재생시간에 맞는 뼈의 상태 행렬을 만들어 낸다.
// 3. 같은 이름을 가진 채널이 다수 존재할 수 있다.

namespace Engine
{

	class Model;
	class Bone;

	class Channel final : public BaseObject
	{
	public:
		Channel();

	public:
		HRESULT						Initialize(const aiNodeAnim* pAIChannel, const Model* pModel);
		HRESULT						Initialize(AI_CHANNEL_INFO CHInfo);
		void						UpdateTransformationMatrix(_float fCurrentTraackPosition, _uint* pKeyFrameIndex, const vector<unique_ptr<Bone>>& Bones);
		void						UpdateTransformationMatrix(_float fCurrentTraackPosition, _float fInterpolateTime, _uint* pKeyFrameIndex, KEYFRAME TargetKeyFrame, const vector<unique_ptr<Bone>>& Bones);

	public:
		void						AddKeyFrame(KEYFRAME Keyframe) { keyFrames.push_back(Keyframe); }
		vector<KEYFRAME>&			GetKeyFrameVector() { return keyFrames; }
		KEYFRAME					GetFirstKeyFrame() { return keyFrames.front(); }
		KEYFRAME					GetSecondKeyFrame();
		_uint						GetBoneIndex() { return boneIndex; }
		const _char*				GetChannelName() { return name; }

	private:
		_char						name[MAX_PATH] = {};
		_uint						numKeyFrames = {};
		vector<KEYFRAME>			keyFrames;
		_uint						boneIndex = {};

	public:
		static shared_ptr<Channel>	Create(AI_CHANNEL_INFO CHInfo);
		static shared_ptr<Channel>	Create(const aiNodeAnim* pAIChannel, const Model* pModel);
		~Channel() override;

	};

}