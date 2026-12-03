#pragma once
#include "VIBuffer.h"

namespace Engine
{

class QuadTree;

class ENGINE_API VIBufferTerrain final : public VIBuffer
{
private:
	VIBufferTerrain(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	VIBufferTerrain(const VIBufferTerrain& Prototype);
	virtual ~VIBufferTerrain() override = default;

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

	QuadTree*							quadTree = nullptr;

public:
	static			VIBufferTerrain*	Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, const _tchar* pHeightMapFilePath);
	virtual			Component*			Clone(void* pArg) override;
	virtual			void				Free() override;
};

}