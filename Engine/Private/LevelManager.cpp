#include "LevelManager.h"
#include "Level.h"
#include "GameInstance.h"

LevelManager::LevelManager()
    :
    gameInstance(GameInstance::GetInstance())
{
}

HRESULT LevelManager::OpenLevel(_int iLevelIndex, unique_ptr<Level> pNewLevel)
{
    /* 오브젝트 매니져에 추가 해놓은 기존 레벨용 객체들을 삭제한다. */
    /* 컴포넌트 매니져에 추가 해놓은 기존 레벨용 객체들을 삭제한다. */

    if (!pNewLevel) return E_INVALIDARG;

    if (nullptr != currentLevel)
        gameInstance->Clear(currentLevelID);

    ResetRef(currentLevel);

    currentLevel = move(pNewLevel);
    currentLevelID = iLevelIndex;

    return S_OK;
}

void LevelManager::Update(const _float& fTimeDelta)
{
    if (nullptr != currentLevel)
        currentLevel->Update(fTimeDelta);
}

HRESULT LevelManager::Render()
{
    if (nullptr != currentLevel)
        currentLevel->Render();

    return S_OK;
}

Level* LevelManager::GetCurrentLevel()
{
    if (nullptr == currentLevel)
        return nullptr;
    return currentLevel.get();
}

unique_ptr<LevelManager> LevelManager::Create()
{
    return make_unique<LevelManager>();
}

LevelManager::~LevelManager()
{

    gameInstance = nullptr;
    ResetRef(currentLevel);
}
