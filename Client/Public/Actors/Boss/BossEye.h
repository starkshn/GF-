#pragma once
#include "ClientDefines.h"
#include "MonsterWeaponBase.h"

namespace Client
{

	class BossEye final : public MonsterWeaponBase
	{
	public:
		BossEye(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		BossEye(const BossEye& Prototype);

	public:
		virtual HRESULT					InitializePrototype() override;
		virtual HRESULT					Initialize(void* pArg) override;
		virtual void					PriorityUpdate(_float fTimeDelta) override;
		virtual void					Update(_float fTimeDelta) override;
		virtual void					LateUpdate(_float fTimeDelta) override;
		virtual HRESULT					Render() override;

	public:
		_matrix							GetBossHandWorldMatrix() { return XMLoadFloat4x4(&bossHandMatrix); }
		_matrix							GetBossSmashWorldMatrix() { return XMLoadFloat4x4(&bossSmashMatrix); }

	private:
		_float4x4						bossHandMatrix;
		_float4x4						bossSmashMatrix;

	private:
		virtual HRESULT					ReadyComponents() override;
		virtual HRESULT					BindShaderResources() override;

	public:
		static shared_ptr<BossEye>		Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		virtual shared_ptr<GameObject>	Clone(void* pArg);
		~BossEye() override;
	};

}