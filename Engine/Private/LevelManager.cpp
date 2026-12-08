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

    if (nullptr != curLevel)
        gameInstance->Clear(curLevelID);

    ResetRef(curLevel);

    curLevel = move(pNewLevel);
    curLevelID = iLevelIndex;

    return S_OK;
}

void LevelManager::Update(const _float& fTimeDelta)
{
    if (nullptr != curLevel)
        curLevel->Update(fTimeDelta);
}

HRESULT LevelManager::Render()
{
    if (nullptr != curLevel)
        curLevel->Render();

    return S_OK;
}

Level* LevelManager::GetCurLevel()
{
    if (nullptr == curLevel)
        return nullptr;
    return curLevel.get();
}

unique_ptr<LevelManager> LevelManager::Create()
{
    return make_unique<LevelManager>();
}

LevelManager::~LevelManager()
{

    gameInstance = nullptr;
    ResetRef(curLevel);
}
