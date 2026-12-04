#pragma once
#include "BaseObject.h"


namespace Engine
{

class GameInstance;

class QuadTree final : public BaseObject
{
public:
	enum CORNER { COR_LT, COR_RT, COR_RB, COR_LB, COR_END};
	enum NEIGHBOR { NEIGHBOR_LEFT, NEIGHBOR_TOP, NEIGHBOR_RIGHT, NEIGHBOR_BOTTOM, NEIGHBOR_END };

private:
	QuadTree();
	virtual ~QuadTree() = default;

public:
	HRESULT		Initialize(_uint iLT, _uint iRT, _uint iRB, _uint iLB);
	void		Culling(const _float3* pVertexPositions, _uint* pIndices, _uint* pNumIndices, _fmatrix WorldMatrixInv);
	void		MakeNeighbors();

private:
	_uint							corners[COR_END] = {};
	_uint							center = {};
	QuadTree*						children[COR_END] = { nullptr };
	GameInstance*					gameInstance = nullptr;

	QuadTree*						neighbors[NEIGHBOR_END];

private:
	_bool							IsDraw(const _float3* pVertexPos, _fmatrix WorldMatrixInv);

public:
	static QuadTree* Create(_uint iLT, _uint iRT, _uint iRB, _uint iLB);
	virtual void Free() override;
};

}