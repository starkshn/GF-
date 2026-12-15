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

	loader = Loader::Create(device.Get(), deviceContext.Get(), nextLevelID);
	if (nullptr == loader)
		return E_FAIL;

	return S_OK;
}

void LevelLoading::Update(const _float& fTimeDelta)
{
	if (loader->IsFinished())
	{
		unique_ptr<Level> pNewLevel;

		switch (nextLevelID)
		{
		case LEVEL_TOOL:
			pNewLevel = LevelTool::Create(device.Get(), deviceContext.Get());
			break;
		}

		if (nullptr == pNewLevel)
			return;

		SetWindowText(g_hWnd, TEXT("Map Tool - Editor"));
		if (FAILED(gameInstance->OpenLevel(nextLevelID, move(pNewLevel))))
			return;
	}
}

HRESULT LevelLoading::Render()
{
#ifdef _DEBUG
	loader->Show_Debug();
#else
	SetWindowText(g_hWnd, TEXT("Loading Map Tool..."));
#endif

	return S_OK;
}

unique_ptr<LevelLoading> LevelLoading::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, LEVELID eNextLevelID)
{
	auto pInst = make_unique<LevelLoading>(pDevice, pContext);

	if (FAILED(pInst->Initialize(eNextLevelID)))
	{
		SHOW_ERROR_MESSAGE("Failed to Created : CLevel_Loading");
		return nullptr;
	}

	return pInst;
}

LevelLoading::~LevelLoading()
{

	// CLevel_Loading이 들고 있기 때문에 release반드시 해주어야 한다. 안하면 당연히 leak 발생한다.
	ResetRef(loader);
}
