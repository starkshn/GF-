#pragma once
#include "ToolDefines.h"
#include "Level.h"

namespace Tool
{

	class LevelTool final : public Level
	{
	public:
		LevelTool(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);

	public:
		virtual HRESULT					Initialize() override;
		virtual void					Update(const _float& fTimeDelta) override;
		virtual HRESULT					Render() override;

	private:
		HRESULT							Ready_Layer_Test_Camera(const _wstring& strLayerTag);
		HRESULT							ReadyLayerMainCamera(const _wstring& strLayerTag);

		HRESULT							ReadyLayerTempWater(const _wstring& strLayerTag);
		HRESULT							ReadyLayerTerrain(const _wstring& strLayerTag);

	private:
		void							ResetVtxCnt(_int iCntX, _int iCntZ);


	private:
		void							Initialize_IMGUI();

	public:
		static unique_ptr<LevelTool>	Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		~LevelTool() override;
	};

}