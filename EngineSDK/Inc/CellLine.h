#pragma once
#include "GameObject.h"

namespace Engine
{

class Shader;
class VIBufferLine;

// 디버그용 Draw 컴포넌트 객체

class ENGINE_API CellLine final : public GameObject
{
private:
	CellLine(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CellLine(const CellLine& Prototype);
	virtual ~CellLine() = default;

public:
	virtual HRESULT		InitializePrototype();
	virtual HRESULT		Initialize(void* pArg);

public:
	// Call-By-Value로 월드 행렬을 매틱 받아온다.
	virtual void		Update(_fmatrix vWorld);

	void				UpdateLine(const _fvector& vStart, const _fvector& vEnd);

	void				SetStartEndLinePos(_fvector vStart, _fvector vEnd);

#ifdef _DEBUG

	virtual HRESULT		Render();

#endif

private:
	Shader*			shader = nullptr;
	VIBufferLine*		viBuffer = nullptr;

	_float3				start;
	_float3				end;

private:
	static _float4x4	worldMatrix;

public:
	static CellLine*	Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual GameObject* Clone(void* pArg) override;
	virtual void		Free() override;
};

}