#pragma once
#include "ClientDefines.h"
#include "MonsterBodyBase.h"

namespace Engine
{

	class Shader;

}
namespace Client
{

	class BossBody final : public MonsterBodyBase
	{
	public:
		BossBody(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		BossBody(const BossBody& Prototype);

	public:
		virtual HRESULT					InitializePrototype() override;
		virtual HRESULT					Initialize(void* pArg) override;
		virtual void					PriorityUpdate(_float fTimeDelta) override;
		virtual void					Update(_float fTimeDelta) override;
		virtual void					LateUpdate(_float fTimeDelta) override;
		virtual HRESULT					Render() override;

	private:
		virtual void					InitializeAnimNameAndIndex() override;

	private:
		virtual void					AnimationEnd(_uint iCurrentModelIndex = 0) override;

	private:
		virtual string					GetAnimationNameByState(_uint iState) override;

	private:
		_bool							IsUsedAttackAlert(string strAlertName);
		void							ResetAttackAlert(string strAlertName);
		void							UseAttackAlert(string strAlertName);

		virtual void					FindAlertPoint(_uint iMonsterState, _uint iState, string strCompAnimName, string AlertPointName) override;
		virtual void					FindAlertPointSounds(_uint iMonsterState, _uint iState, string strCompAnimName, string AlertPointName) override;


		void							CheckAlertPointSoundName() override;



		virtual void					EndNoise() override;


	private:
		map<string, _bool>				attackAlertChecks;


	private:
		_bool							deathEffectStarted = false;
		_float							deadMaxTime = 8.f;
		_float							deadAccTime = 0.f;

		_bool							render = true;

	private:
		virtual HRESULT					ReadyComponents() override;
		virtual HRESULT					BindShaderResources() override;

	public:
		static shared_ptr<BossBody>		Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		virtual shared_ptr<GameObject>	Clone(void* pArg) override;
		~BossBody() override;
	};

}