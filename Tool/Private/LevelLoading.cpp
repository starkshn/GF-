#include "GameInstance.h"
#include "LevelLoading.h"
#include "Loader.h"
#include "LevelTool.h"

LevelLoading::LevelLoading(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: Level{ pDevice, pContext }
{

}

HRESULT LevelLoading::Initialize(const LEVELID eNextLevelID)
{
	nextLevelID = eNextLevelID;

	loader = Loader::Create(device, deviceContext, nextLevelID);
	if (nullptr == loader)
		return E_FAIL;

	return S_OK;
}

void LevelLoading::Update(const _float& fTimeDelta)
{
	if (true == loader->IsFinished() && GetKeyState(VK_SPACE) & 0x8000)
	{
		Level* pNewLevel = { nullptr };

		switch (nextLevelID)
		{
		case LEVEL_TOOL:
			pNewLevel = LevelTool::Create(device, deviceContext);
			break;
		}

		if (nullptr == pNewLevel)
			return;

		if (FAILED(gameInstance->OpenLevel(nextLevelID, pNewLevel)))
			return;
	}
}

HRESULT LevelLoading::Render()
{
#ifdef _DEBUG
	loader->Show_Debug();
#endif

	return S_OK;
}

LevelLoading* LevelLoading::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, LEVELID eNextLevelID)
{
	LevelLoading* pInst = new LevelLoading(pDevice, pContext);

	if (FAILED(pInst->Initialize(eNextLevelID)))
	{
		SHOW_ERROR_MESSAGE("Failed to Created : CLevel_Loading");
		Safe_Release(pInst);
	}

	return pInst;
}

void LevelLoading::Free()
{
	__super::Free();

	// CLevel_Loading이 들고 있기 때문에 release반드시 해주어야 한다. 안하면 당연히 leak 발생한다.
	Safe_Release(loader);
}
