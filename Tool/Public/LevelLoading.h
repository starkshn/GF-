#pragma once

#include "ToolDefines.h"
#include "Level.h"


namespace Tool
{

	class Loader;

	class LevelLoading final : public Level
	{
	public:
		LevelLoading(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);

	public:
		virtual HRESULT					Initialize(const LEVELID eNextLevelID);
		virtual void					Update(const _float& fTimeDelta) override;
		virtual HRESULT					Render() override;

	private:
		LEVELID							nextLevelID = LEVEL_END;
		unique_ptr<Loader>				loader;

	public:
		static unique_ptr<LevelLoading>	Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, LEVELID eNextLevelID);
		~LevelLoading() override;
	};

}