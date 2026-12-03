#pragma once
#include "GameObject.h"
#include "Model.h"

namespace Engine
{

class ENGINE_API ContainerObject abstract : public GameObject
{
public:
	typedef struct container_descs : public GAMEOBJECT_DESC
	{
		_uint	iNumPartObjects;

	} CONTAINER_OBJECT_DESC;

protected:
	ContainerObject(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	ContainerObject(const ContainerObject& Prototype);
	virtual ~ContainerObject() = default;

public:
	virtual HRESULT				InitializePrototype() override;
	virtual HRESULT				Initialize(void* pArg) override;
	virtual void				PriorityUpdate(_float fTimeDelta) override;
	virtual void				Update(_float fTimeDelta) override;
	virtual void				LateUpdate(_float fTimeDelta) override;
	virtual HRESULT				Render() override;

public:
	virtual Component*			GetComponent(const _wstring& strCompTag) override;
	virtual Component*			GetComponent(_uint iPartObjectIndex, const _wstring& strPartComponentTag);

	/* 이 객체를 구성하기위한 부품(몸, 헤드, 무기, 이펙트, 사운드) 객체들 */
protected:
	vector<GameObject*>		partObjects;

public:
	virtual GameObject*		Clone(void* pArg) abstract;
	virtual void				Free() override;
	
};

}