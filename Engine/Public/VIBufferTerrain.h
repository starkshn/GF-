#pragma once
#include "VIBuffer.h"

namespace Engine
{

	class QuadTree;

	class ENGINE_API VIBufferTerrain final : public VIBuffer
	{
	public:
		VIBufferTerrain(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		VIBufferTerrain(const VIBufferTerrain& Prototype);

	public:
		virtual HRESULT						InitializePrototype(const _tchar* pHeightMapFilePath);
		virtual HRESULT						Initialize(void* pArg) override;

		void								Culling(_fmatrix WorldMatrix);


	public:
		_uint								GetVerticesX() { return numVerticesX; }
		_uint								GetVerticesZ() { return numVerticesZ; }

		const vector<VTX_NORTEX>&			GetVerticesVector();

	private:
		_uint								numVerticesX = 0;
		_uint								numVerticesZ = 0;

		vector<VTX_NORTEX>					vecVertices;

		shared_ptr<QuadTree>				quadTree;

	public:
		static unique_ptr<VIBufferTerrain>	Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, const _tchar* pHeightMapFilePath);
		virtual unique_ptr<Component>		Clone(void* pArg) override;
		~VIBufferTerrain() override;
	};

}