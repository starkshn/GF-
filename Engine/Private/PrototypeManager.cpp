#include "PrototypeManager.h"
#include "GameObject.h"
#include "Component.h"

PrototypeManager::PrototypeManager()
{
	
}

HRESULT PrototypeManager::Initialize(_uint iNumLevels)
{
	if (nullptr != prototypes)
		return E_FAIL;

	// iNumLevels 클라의 레벨 개수 만큼 동적할당 하겠다.
	prototypes = new PROTOTYPE[iNumLevels];

	numLevels = iNumLevels;

	return S_OK;
}

HRESULT PrototypeManager::AddPrototype(_uint iLevelIndex, const _wstring& strPrototypeTag, BaseObject* pPrototype)
{
	if (nullptr == pPrototype || iLevelIndex >= numLevels || nullptr != FindPrototype(iLevelIndex, strPrototypeTag))
		return E_FAIL;

	// 왜 insert를 안 쓰고 emplace를 썻나?
	// - https://www.notion.so/std-map-fdb0babe92d6482ea21e03d02a0fdefe?pvs=4 
	auto ret = prototypes[iLevelIndex].emplace(strPrototypeTag, pPrototype);
	
	return S_OK;
}

BaseObject* PrototypeManager::ClonePrototype(Engine::PROTOTYPE eType, _uint iLevelIndex, const _wstring& strPrototypeTag, void* pArg)
{
	BaseObject* pProtoType = FindPrototype(iLevelIndex, strPrototypeTag);
	if (!pProtoType) 
		return nullptr;

	BaseObject* pCopyObj = nullptr;
	
	switch (eType)
	{
	case Engine::PROTOTYPE::PROTO_GAMEOBJ:
	{
		auto prototype = dynamic_cast<GameObject*>(pProtoType);
		if (nullptr == prototype)
			return nullptr;
		pCopyObj = prototype->Clone(pArg);
		break;
	}
	case Engine::PROTOTYPE::PROTO_COMPONENT:
	{
		auto prototype = dynamic_cast<Component*>(pProtoType);
		if (nullptr == prototype)
			return nullptr;
		pCopyObj = prototype->Clone(pArg).release();
		break;
	}
	default:
		break;
	}

	if (nullptr == pCopyObj)
		return nullptr;

	return pCopyObj;
}

void PrototypeManager::Clear(_uint iLevelIdx)
{
	if (iLevelIdx >= numLevels)
		return;
	
	for (auto& pair : prototypes[iLevelIdx])
		SafeRelease(pair.second);

	prototypes[iLevelIdx].clear();
}

BaseObject* PrototypeManager::FindPrototype(_uint iLevelIndex, const _wstring& strPrototypeTag)
{
	if (iLevelIndex >= numLevels)
		return nullptr;

	auto iter = prototypes[iLevelIndex].find(strPrototypeTag);
	if (iter == prototypes[iLevelIndex].end())
		return nullptr;

	return iter->second;
}

PrototypeManager* PrototypeManager::Create(_uint iNumLevels)
{
	PrototypeManager* pInst = new PrototypeManager();

	if (FAILED(pInst->Initialize(iNumLevels)))
	{
		SHOW_ERROR_MESSAGE("Failed to Created : CPrototype_Manager");
		SafeRelease(pInst);
	}

	return pInst;
}

PrototypeManager::~PrototypeManager()
{

	for (_uint i = 0; i < numLevels; ++i)
	{
		for (auto& pair : prototypes[i])
			SafeRelease(pair.second);

		prototypes[i].clear();
	}

	SafeDeleteArray(prototypes);
}

unique_ptr<Component> PrototypeManager::CloneComponent(_uint levelIndex, const _wstring& tag, void* arg)
{
    auto prototype = dynamic_cast<Component*>(FindPrototype(levelIndex, tag));
    return prototype ? prototype->Clone(arg) : nullptr;
}
