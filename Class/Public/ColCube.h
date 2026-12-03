#pragma once
#include "ToolDefines.h"
#include "GameObject.h"

namespace Engine
{

class ColBoundingBox;

}
namespace Tool
{

class ColCube final : public GameObject
{
private:
	ColCube(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	ColCube(const ColCube& Prototype);
	virtual ~ColCube() override = default;

public:
	virtual HRESULT			InitializePrototype() override;
	virtual HRESULT			Initialize(void* pArg) override;
	virtual void			PriorityUpdate(_float fTimeDelta) override;
	virtual void			Update(_float fTimeDelta) override;
	virtual void			LateUpdate(_float fTimeDelta) override;
	virtual HRESULT			Render() override;

private:
	HRESULT					Ready_Components();


private:
	ColBoundingBox*			boundingBox = nullptr;

public:
	static ColCube*		Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual GameObject*	Clone(void* pArg);
	virtual void			Free() override;
};

}