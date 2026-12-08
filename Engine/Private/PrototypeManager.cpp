#include "PrototypeManager.h"
#include "GameObject.h"
#include "Component.h"

PrototypeManager::PrototypeManager()
{

}

HRESULT PrototypeManager::Initialize(_uint iNumLevels)
{
	if (!prototypes.empty())
		return E_FAIL;

	// iNumLevels 클라의 레벨 개수 만큼 동적할당 하겠다.
	prototypes = vector<map<_wstring, unique_ptr<Component>>>(iNumLevels);

	numLevels = iNumLevels;
    objectPrototypes.resize(numLevels);

	return S_OK;
}

HRESULT PrototypeManager::RegisterComponentPrototype(_uint iLevelIndex, const _wstring& strPrototypeTag, unique_ptr<Component> pPrototype)
{
	if (nullptr == pPrototype || iLevelIndex >= numLevels || nullptr != FindComponentPrototype(iLevelIndex, strPrototypeTag) || objectPrototypes[iLevelIndex].count(strPrototypeTag))
		return E_FAIL;

	// 왜 insert를 안 쓰고 emplace를 썻나?
	// - https://www.notion.so/std-map-fdb0babe92d6482ea21e03d02a0fdefe?pvs=4
	auto ret = prototypes[iLevelIndex].emplace(strPrototypeTag, move(pPrototype));

	return S_OK;
}

shared_ptr<GameObject> PrototypeManager::CloneGameObject(_uint levelIndex, const _wstring& tag, void* arg)
{
    if (levelIndex >= objectPrototypes.size()) return nullptr;
    auto iter = objectPrototypes[levelIndex].find(tag);
    return iter == objectPrototypes[levelIndex].end() ? nullptr : iter->second->Clone(arg);
}

HRESULT PrototypeManager::RegisterObjectPrototype(_uint levelIndex, const _wstring& tag, const shared_ptr<GameObject>& prototype)
{
    if (!prototype || levelIndex >= objectPrototypes.size() || FindComponentPrototype(levelIndex, tag)) return E_FAIL;
    return objectPrototypes[levelIndex].emplace(tag, prototype).second ? S_OK : E_FAIL;
}

void PrototypeManager::Clear(_uint iLevelIdx)
{
	if (iLevelIdx >= numLevels)
		return;

	prototypes[iLevelIdx].clear();
    objectPrototypes[iLevelIdx].clear();
}

Component* PrototypeManager::FindComponentPrototype(_uint iLevelIndex, const _wstring& strPrototypeTag)
{
	if (iLevelIndex >= numLevels)
		return nullptr;

	auto iter = prototypes[iLevelIndex].find(strPrototypeTag);
	if (iter == prototypes[iLevelIndex].end())
		return nullptr;

	return iter->second.get();
}

unique_ptr<PrototypeManager> PrototypeManager::Create(_uint iNumLevels)
{
	auto pInst = make_unique<PrototypeManager>();

	if (FAILED(pInst->Initialize(iNumLevels)))
	{
		SHOW_ERROR_MESSAGE("Failed to Created : CPrototype_Manager");
		return nullptr;
	}

	return pInst;
}

PrototypeManager::~PrototypeManager()
{
    // Release component prototypes before the member containers are destroyed.
    for (auto& levelPrototypes : prototypes)
        levelPrototypes.clear();
}

unique_ptr<Component> PrototypeManager::CloneComponent(_uint levelIndex, const _wstring& tag, void* arg)
{
    auto prototype = FindComponentPrototype(levelIndex, tag);
    return prototype ? prototype->Clone(arg) : nullptr;
}
