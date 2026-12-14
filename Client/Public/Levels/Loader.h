#pragma once
#include "ClientDefines.h"
#include "BaseObject.h"
#include <atomic>

// 서브 스레드를 생성한다.
// 다음 레벨에 필요한 자원을 로드하는 역할

namespace Engine
{

	class GameInstance;

}
namespace Client
{

	class Loader final : public BaseObject
	{
	public:
		Loader(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);

	public:
		HRESULT						Initialize(LEVELID eNextLevelID);
		HRESULT						Loading();

		void						Render();


#ifdef _DEBUG
	public:
		void						Show_Debug();
#endif

	public:
		void						UpdateProgressUI();
		bool						HasFailed() const { const HRESULT result = loadingResult.load(); return result != E_PENDING && FAILED(result); }
		_bool						IsFinished() const { return loadingResult.load() == S_OK; }


	private:
		HRESULT						LoaReadyLoad();

		// Load Levels...
	private:
		HRESULT						LoadingLevelLogo();
		HRESULT						LoadingLevelGamePlay();
		HRESULT						LoadingLevelBoss();

	private:
		HRESULT						LoadLevelGlobalShaders();
		HRESULT						LoadLevelGlobalComponents();
		HRESULT						LoadLevelGlobalProjectiles();
		HRESULT						LoadLevelGlobalParticles();
		HRESULT						LoadLevelGlobalPlayer();
		HRESULT						LoadLevelGlobalMonsters();
		HRESULT						LoadLevelGlobalTriggers();
		HRESULT						LoadLevelGlobalCamera();
		HRESULT						LoadLevelGlobalEffect();
		HRESULT						LoadLevelGlobalEffectModel();
		HRESULT						LoadLevelGlobalEffectTrail();

		HRESULT						LoadLevelGlobalUI();

		HRESULT						LoadLevelGlobalTorch();
		HRESULT						LoadLevelGlobalToonSphere();


	private:
		HRESULT						LoadGamePlayStages();

		HRESULT						LoadGamePlayTerrain();

		HRESULT						LoadGamePlaySkyBox();

		HRESULT						LoadGamePlayWallAABB();

	private:
		HRESULT						LoadLevelBossCamera();
		HRESULT						LoadLevelBossStages();
		HRESULT						LoadLevelBossPlayer();
		HRESULT						LoadLevelBossBoss();
		HRESULT						LoadLevelBossSkyBox();
		HRESULT						LoadLevelBossProjectile();


	private:
		ComPtr<ID3D11Device>		device;
		ComPtr<ID3D11DeviceContext>	deviceContext;
		LEVELID						nextLevelID = { LEVEL_END };
		HANDLE						hThread = {};
		GameInstance*				gameInstance = nullptr;

	private:
		std::atomic<HRESULT>		loadingResult{ E_PENDING };
		std::atomic<const TCHAR*>	loadingText{ TEXT("Loading...") };
		std::atomic<int>			completedSteps{ 0 };
		int							totalSteps = 1;

	public:
		static unique_ptr<Loader>	Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, LEVELID eNextLevelID);
		~Loader() override;
	};

}