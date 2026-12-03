#include "ContainerObject.h"

ContainerObject::ContainerObject(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: 
	GameObject(pDevice, pContext)
{
}

ContainerObject::ContainerObject(const ContainerObject& Prototype)
	:
	GameObject(Prototype)
{
}

HRESULT ContainerObject::InitializePrototype()
{
	return S_OK;
}

HRESULT ContainerObject::Initialize(void* pArg)
{
	if (nullptr != pArg)
	{
		CONTAINER_OBJECT_DESC* pDesc = static_cast<CONTAINER_OBJECT_DESC*>(pArg);
		partObjects.resize(pDesc->iNumPartObjects);
	}

	if (FAILED(__super::Initialize(pArg)))
		return E_FAIL;

	return S_OK;
}

void ContainerObject::PriorityUpdate(_float fTimeDelta)
{
	for (auto& pPartObject : partObjects)
		if (nullptr != pPartObject)
			pPartObject->PriorityUpdate(fTimeDelta);
}

void ContainerObject::Update(_float fTimeDelta)
{
	for (auto& pPartObject : partObjects)
		if (nullptr != pPartObject)
			pPartObject->Update(fTimeDelta);
}

void ContainerObject::LateUpdate(_float fTimeDelta)
{
	for (auto& pPartObject : partObjects)
		if (nullptr != pPartObject)
			pPartObject->LateUpdate(fTimeDelta);
}

HRESULT ContainerObject::Render()
{
	return S_OK;
}

Component* ContainerObject::GetComponent(const _wstring& strCompTag)
{
	auto iter = components.find(strCompTag);

	if (iter != components.end())
		return iter->second;

	return nullptr;
}

Component* ContainerObject::GetComponent(_uint iPartObjectIndex, const _wstring& strPartComponentTag)
{
	if (iPartObjectIndex >= partObjects.size())
		return nullptr;

	return partObjects[iPartObjectIndex]->GetComponent(strPartComponentTag);
}

void ContainerObject::Free()
{
	__super::Free();

	for (auto& pPartObj : partObjects)
		SafeRelease(pPartObj);

	partObjects.clear();
}
