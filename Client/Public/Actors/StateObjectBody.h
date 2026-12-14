#pragma once
#include "ClientDefines.h"
#include "PartObject.h"
#include "Model.h"

namespace Engine
{

	class Shader;

}
namespace Client
{

	class StateObjectContainer;

	class StateObjectBody : public PartObject
	{
	public:
		typedef struct state_object_body_desc : public PARTOBJECT_DESC
		{
			_uint*					pState;
			_uint*					pPrevState;
			_uint					iNumModels;
			StateObjectContainer*	pOwner;

		} STATE_OBJECT_BODY_DESC;

	public:
		StateObjectBody(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		StateObjectBody(const StateObjectBody& Prototype);

	public:
		virtual HRESULT				InitializePrototype() override;
		virtual HRESULT				Initialize(void* pArg) override;
		virtual void				PriorityUpdate(_float fTimeDelta) override;
		virtual void				Update(_float fTimeDelta) override;
		virtual void				LateUpdate(_float fTimeDelta) override;
		virtual HRESULT				Render() override;

	private:
		virtual void				SetPlayAnimation(_uint iState) {}
		virtual void				ChangeAnimation(_uint iState, _uint iCurrentModelIndex = 0) {}
		virtual void				ChangeAnimationByAnimIndex(_uint iFrom, _uint iTo, _uint iModelIndex = 0) {}
		virtual void				AnimationEnd(_uint iCurrentModelIndex = 0) {}

	private:
		virtual void				ChangeAnimationWhenEnd(_uint iCurrentModelIndex = 0) {}
		virtual void				ChangeAnimationWhenPlaying(_uint iState, _uint iCurrentModelIndex = 0) {}
		virtual void				ChangeAnimationWhenPlayingByAnimIndex(_uint iFrom, _uint iTo, _uint iCurrentModelIndex = 0) {}
		virtual void				ChangeAnimationImmediately(_uint iState, _uint iCurrentModelIndex = 0) {}
		virtual void				ChangeAnimationImmediatelyByAnimIndex(_uint iTo, _uint iCurrentModelIndex = 0) {}
		virtual void				ChangeAnimationInterpolation(_uint iCurrentModelIndex = 0) {}
		virtual void				ChangeAnimationInterpolationByAnimIndex(_uint iFrom, _uint iTo, _uint iCurrentModelIndex = 0) {}

	public:
		const _float4x4*			GetBoneCombiedMatrix(const _char* pBoneName) const { return modelComs[currentModelIndex]->GetBoneCombinedMatrix(pBoneName); }
		Model*						GetModelByName(string strName);

	public:
		virtual _int				GetAnimationIndexByState(_uint iState, _uint iModelIndex = 0);
		virtual string				GetAnimationNameByAnimationName(string strAnimKeyName, _uint iModelIndex = 0);
		virtual _int				GetAnimationIndexByAnimationName(string strAnimName, _uint iModelIndex = 0);
		virtual string				GetAnimationNameByState(_uint iState);
		virtual string				GetAnimationNameByAnimationIndex(_int iAnimationIndex, _uint iModelIndex = 0);
		_uint						GetCurrentModelIndex() { return currentModelIndex; }

		void						SetCurrentModelIndex(_uint iCurrentModelIndex) { currentModelIndex = iCurrentModelIndex; }

	protected:
		virtual void				FindAlertPoint(_uint iCurState, _uint iState, string strCompAnimName, string AlertPointName) {};
		virtual void				FindAlertPointSounds(_uint iCurState, _uint iState, string strCompAnimName, string AlertPointName) {};

		virtual void				CheckAlertPointSoundName() {};


	protected:
		Shader*						shaderCom = nullptr;
		vector<Model*>				modelComs;

	protected:
		StateObjectContainer*		owner = nullptr;

	protected:
		_uint*						state = nullptr;
		_uint*						prevState = nullptr;
		_uint						curState = 1;

	protected:
		_uint						numModels = 0;

	private:
		_uint						currentModelIndex = 0;

	protected:
		vector<map<string, _int>>	modelsAnimationNames;
		_bool						isAnimationPlaying = false;
		_bool						isInterpolationing = false;

	protected:
		string						prevAlertName = "NONE";

	private:
		virtual HRESULT				ReadyComponents();
		virtual HRESULT				BindShaderResources();

	public:
		~StateObjectBody() override;
	};

}