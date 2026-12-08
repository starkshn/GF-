#pragma once
#include "ClientDefines.h"
#include "GameObject.h"

namespace Engine
{
	class Shader;
	class Model;
}

namespace Client
{
	class ToonSphere final : public GameObject
	{
	public:
		ToonSphere(ID3D11Device* device, ID3D11DeviceContext* deviceContext);
		ToonSphere(const ToonSphere& prototype);
		~ToonSphere() override = default;
		static shared_ptr<ToonSphere>	Create(ID3D11Device* device, ID3D11DeviceContext* deviceContext);
		shared_ptr<GameObject>			Clone(void* arg) override;
		HRESULT							Initialize(void* arg) override;
		void							LateUpdate(_float timeDelta) override;
		HRESULT							Render() override;

	private:
		HRESULT							ReadyComponents();
		HRESULT							BindShaderResources();
		Shader*							shaderCom = nullptr;
		Model*							modelCom = nullptr;
	};
}
