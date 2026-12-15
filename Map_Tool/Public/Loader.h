#pragma once

#include "ToolDefines.h"
#include "BaseObject.h"
#include <atomic>


// 서브 스레드를 생성한다.
// 다음 레벨에 필요한 자원을 로드하는 역할


//

namespace Engine
{

	class GameInstance;

}
namespace Tool
{

	class Loader final : public Engine::BaseObject
	{
	public:
		Loader(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);

	public:
		HRESULT						Initialize(LEVELID eNextLevelID);
		HRESULT						Loading();


		// Load Levels...
	private:
		HRESULT						LoadingLevelTool();
		HRESULT						LoadStage();


	private:
		HRESULT						ReadyModelPlayer();
		HRESULT						ReadyModelMonsters();
		HRESULT						ReadyTerrain();
		HRESULT						ReadyTestModel();
		HRESULT						ReadyBuffers();
		HRESULT						ReadyCompBoundingBox();
		HRESULT						ReadyCollider();
		HRESULT						ReadyCellLine();
		HRESULT						ReadyParticles();

		HRESULT						ReadySpawnTrigger();
		HRESULT						ReadyInterMove();

		HRESULT						ReadyNavMesh();


#ifdef _DEBUG
	public:
		void						Show_Debug();
#endif

	public:
		_bool						IsFinished() const { return isFinished; }


	private:
		ComPtr<ID3D11Device>		device;
		ComPtr<ID3D11DeviceContext>	deviceContext;
		LEVELID						nextLevelID = { LEVEL_END };
		HANDLE						hThread = {};
		CRITICAL_SECTION			criticalSection = { nullptr };
		GameInstance*				gameInstance = nullptr;

	private:
		std::atomic_bool			isFinished = { false };
		_tchar						loadingText[MAX_PATH] = {};

	public:
		static unique_ptr<Loader>	Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, LEVELID eNextLevelID);
		~Loader() override;
	};

}