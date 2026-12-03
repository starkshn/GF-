#include "LevelManager.h"
#include "Level.h"
#include "GameInstance.h"

LevelManager::LevelManager()
    :
    gameInstance(GameInstance::GetInstance())
{
    SafeAddRef(gameInstance);
}

HRESULT LevelManager::OpenLevel(_int iLevelIndex, Level* pNewLevel)
{
    /* 오브젝트 매니져에 추가 해놓은 기존 레벨용 객체들을 삭제한다. */
    /* 컴포넌트 매니져에 추가 해놓은 기존 레벨용 객체들을 삭제한다. */

    if (nullptr != currentLevel)
        gameInstance->Clear(currentLevelID);

    SafeRelease(currentLevel);

    currentLevel = pNewLevel;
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
    return currentLevel;
}

LevelManager* LevelManager::Create()
{
    return new LevelManager();
}

void LevelManager::Free()
{
    __super::Free();

    SafeRelease(gameInstance);
    SafeRelease(currentLevel);
}
