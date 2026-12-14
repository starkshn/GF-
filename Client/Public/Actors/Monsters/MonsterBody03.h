#pragma once
#include "ClientDefines.h"
#include "MonsterBodyBase.h"

namespace Engine
{
	class Shader;
}
namespace Client
{

	class MonsterBody03 final : public MonsterBodyBase
	{
	public:
		MonsterBody03(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		MonsterBody03(const MonsterBody03& Prototype);

	public:
		virtual HRESULT						InitializePrototype() override;
		virtual HRESULT						Initialize(void* pArg) override;
		virtual void						PriorityUpdate(_float fTimeDelta) override;
		virtual void						Update(_float fTimeDelta) override;
		virtual void						LateUpdate(_float fTimeDelta) override;
		virtual HRESULT						Render() override;

	private:
		virtual void						InitializeAnimNameAndIndex() override;

	private:
		virtual void						AnimationEnd(_uint iCurrentModelIndex = 0) override;

	private:
		virtual string						GetAnimationNameByState(_uint iState) override;

	private:
		void								CheckAlertPointSoundName() override;

	private:
		virtual HRESULT						ReadyComponents() override;
		virtual HRESULT						BindShaderResources() override;

	public:
		static shared_ptr<MonsterBody03>	Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		virtual shared_ptr<GameObject>		Clone(void* pArg) override;
		~MonsterBody03() override;
	};

}