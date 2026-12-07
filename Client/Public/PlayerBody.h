#pragma once
#include "ClientDefines.h"
#include "StateObjectBody.h"
#include "Model.h"

namespace Engine
{
	class Shader;
}
namespace Client
{

	class Player;

	class PlayerBody final : public StateObjectBody
	{

	public:
		PlayerBody(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		PlayerBody(const PlayerBody& Prototype);

	public:
		virtual HRESULT					InitializePrototype() override;
		virtual HRESULT					Initialize(void* pArg) override;
		virtual void					PriorityUpdate(_float fTimeDelta) override;
		virtual void					Update(_float fTimeDelta) override;
		virtual void					LateUpdate(_float fTimeDelta) override;
		virtual HRESULT					Render() override;
		virtual HRESULT					RenderShadow() override;

	private:
		HRESULT							LoadPlayerAnimations();								// .anim파일들 로드하는 함수
		HRESULT							SetupPlayerModelFristTransformationMatrices();
		HRESULT							SetupPlayerModelFirstAnimationsState();

	private:
		virtual void					SetPlayAnimation(_uint iState) override;	void						ResetCurrentEndAnimName() { currentEndAnimName = "NONE"; }
		virtual void					AnimationEnd(_uint iCurrentModelIndex) override;

	private:
		virtual void					ChangeAnimationByAnimIndex(_uint iFrom, _uint iTo, _uint iModelIndex = 0) override;
		virtual void					ChangeAnimationImmediatelyByAnimIndex(_uint iTo, _uint iCurrentModelIndex = 0) override { modelComs[iCurrentModelIndex]->SetCurrentAnimationIndex(iTo); }
		virtual void					ChangeAnimationInterpolationByAnimIndex(_uint iFrom, _uint iTo, _uint iCurrentModelIndex = 0) override;
		void							ChangeAnimationWhenFireEnd(_uint iFrom, _uint iTo, _uint iModelIndex);
		void							ChangeAnimationWhenPutEnd(_uint iFrom, _uint iTo, _uint iModelIndex);
		void							ChangeAnimationWhenDrawEnd(_uint iFrom, _uint iTo, _uint iModelIndex);

	private:
		_uint							GetAnimIndex(string strAnimName, _uint iModelIndex);

	public:
		_int							GetCurrentPlayingAnimIndex() { return modelComs[GetCurrentModelIndex()]->GetCurrentAnimationIndex(); }
		const _float4x4*				GetModelSocketMatrix(string strSocketBoneName, _uint iModelIndex);

	private:
		_bool							CanChangeAnimation();

		virtual void					FindAlertPoint(_uint iCurState, _uint iState, string strCompAnimName, string AlertPointName) override;


	private:
		void							CheckAlertPointSoundName() override;
	
	private:
		Player*							player = nullptr;

	private:
		_uint							prevTickState = 1;
		string							currentEndAnimName = "NONE";


		_uint							curAnimIndex = 0;
		_int							interpolationIndex = 0;

		_float							tempAccTime = 0.f;

	private:
		virtual HRESULT					ReadyComponents() override;
		virtual HRESULT					BindShaderResources() override;

	public:
		static shared_ptr<PlayerBody>	Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		virtual shared_ptr<GameObject>	Clone(void* pArg);
		~PlayerBody() override;
	};

}