#pragma once
#include "ClientDefines.h"
#include "Level.h"

namespace Client
{

	class LevelLogo final : public Level
	{
	public:
		LevelLogo(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);

	public:
		virtual HRESULT					Initialize() override;
		virtual void					Update(const _float& fTimeDelta) override;
		virtual HRESULT					Render() override;

	private:
		HRESULT							ReadyLayerBackGround(const _wstring& strLayerTag);

	public:
		static unique_ptr<LevelLogo>	Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		~LevelLogo() override;
	};

}