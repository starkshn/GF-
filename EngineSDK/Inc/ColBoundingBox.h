#pragma once
#include "Component.h"
#include "Shader.h"
#include "VIBufferColCube.h"


namespace Engine
{

	class Shader;
	class VIBufferColCube;
	class Transform;

	class ENGINE_API ColBoundingBox : public Component
	{
	public:
		ColBoundingBox(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		ColBoundingBox(const ColBoundingBox& Prototype);


	public:
		virtual HRESULT						InitializePrototype(unique_ptr<Shader> pShader, unique_ptr<VIBufferColCube> pVIBuffer);
		virtual HRESULT						Initialize(void* pArg) override;

	public:
		void								UpdateBounds(Transform* pTransform);
		HRESULT								DrawBounds(Transform* pTransform, _matrix viewMat, _matrix projMat);

	public:
		_bool								Check_Picking(_fvector vRayOrigin, _fvector vRayDir, _float& fDist, _float4& vPickingPos);
		_bool								IsUsePicking() { return usePicking; }
		void								SetUsePicking(_bool bUse) { usePicking = bUse; }

		void								SetCurrentPick(_bool bPicked) { curPicked = bPicked; }

	private:
		shared_ptr<Shader>					shaderCom;
		shared_ptr<VIBufferColCube>			viBufferCom;
		ComPtr<ID3D11RasterizerState>		defaultRasterizerState;

	private:
		DirectX::BoundingBox				boundingBox;

	private:
		_bool								usePicking = true;
		_bool								curPicked = false;


	public:
		static unique_ptr<ColBoundingBox>	Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, unique_ptr<Shader> pShader, unique_ptr<VIBufferColCube> pVIBuffer);
		virtual unique_ptr<Component>		Clone(void* pArg) override;
		~ColBoundingBox() override;
	};

}