#pragma once
#include "ClientDefines.h"
#include "Level.h"

namespace Engine
{

	class GameObject;
	class Model;
	class Transform;

}
namespace Client
{

	class LevelBoss final : public Level
	{
	public:
		LevelBoss(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);

	public:
		virtual HRESULT					Initialize() override;
		virtual void					Update(const _float& fTimeDelta) override;
		virtual HRESULT					Render() override;

	private:
		HRESULT							ReadyLights();
		HRESULT							ReadyLayerCameraFree(const _wstring& strLayerTag);
		HRESULT							ReadyLayerParticles(const _wstring& strLayerTag);
		HRESULT							ReadyLayerPlayer(const _wstring& strLayerTag);
		HRESULT							ReadyLayerStages(const _wstring& strLayerTag);
		HRESULT							ReadyLayerBoss(const _wstring& strLayerTag);
		HRESULT							ReadyLayerBossUI(GameObject* pOwner, _int iLevelIdx, _int iMaxHP);
		HRESULT							ReadyLayerUI();

		HRESULT							ReadySkyBox(const _wstring& strLayerTag);
		HRESULT							ReadyBossRock(const _wstring& strLayerTag);
		HRESULT							ReadyMeteors(const _wstring& strLayerTag);

		HRESULT							ReadySkyBox();

	private:
		HRESULT							LoadAABB();
		void							ReadAABB(string strFilePath);
		HRESULT							LoadSpawnTriggers();
		void							ReadSpawnTriggers(string strFilePath, _int iNavMeshIdx, _int iDir = -1);


		HRESULT							LoadPointLights();
		HRESULT							ReadPointlights(string strFilePath, const _wstring& strLayerTagTorch, const _wstring& strLayerTagTorchEffect);
	
	public:
		static unique_ptr<LevelBoss>	Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		~LevelBoss() override;
	};

}