#pragma once
#include "ClientDefines.h"
#include "GameObject.h"
#include "Collider.h"
#include "MonsterBase.h"

namespace Engine
{

class Shader;
class Texture;
class Model;

}
namespace Client
{

class WallAABB;

class Projectile abstract : public GameObject
{
public:

public:
	typedef struct projectile_desc : public GAMEOBJECT_DESC
	{
		PROJECTILE_TYPE ePJType;
		_float3 vDir;
		
	} PROJECTILE_DESC;


protected:
	Projectile(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	Projectile(const Projectile& Prototype);
	virtual ~Projectile() override = default;

public:
	virtual HRESULT			InitializePrototype() override;
	virtual HRESULT			Initialize(void* pArg) override;
	virtual void			PriorityUpdate(_float fTimeDelta) override;
	virtual void			Update(_float fTimeDelta) override;
	virtual void			LateUpdate(_float fTimeDelta) override;
	virtual HRESULT			Render() override;

public:
	virtual _bool			MoveProjectile(_float fTimeDelta);

protected:
	void					CheckColWall();
	void					CheckColMonster();
	void					CheckColPlayer();

public:
	void					SetDir(_fvector vDir) { XMStoreFloat3(&dir, vDir); }

public:
	virtual void			Fire() { fire = true; }
	_bool					IsFire() { return fire; }

protected:
	Shader*				shaderCom = nullptr;
	Model*					modelCom = nullptr;
	Texture*				textureCom = nullptr;
	Collider*				colliderCom = nullptr;

	_wstring				monsterLayers[7] = { TEXT("Layer_Monster01"), TEXT("Layer_Monster02") , TEXT("Layer_Monster03") ,TEXT("Layer_Monster04") , TEXT("Layer_Monster05") , TEXT("Layer_Monster06") ,TEXT("Layer_Boss") };

protected:
	_float3					dir = { 0.f, 0.f, 0.f };
	_bool					fire = false;

	PROJECTILE_TYPE					type;

private:
	virtual HRESULT			ReadyComponents() { return S_OK; }
	virtual HRESULT			BindShaderResources() { return S_OK; }

public:
	virtual	void			Free() override;
};

}