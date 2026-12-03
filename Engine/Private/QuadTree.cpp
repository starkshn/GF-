#include "QuadTree.h"
#include "GameInstance.h"

QuadTree::QuadTree()
	:
	gameInstance(GameInstance::GetInstance())
{
	SafeAddRef(gameInstance);
}

HRESULT QuadTree::Initialize(_uint iLT, _uint iRT, _uint iRB, _uint iLB)
{
	corners[COR_LT] = iLT;
	corners[COR_RT] = iRT;
	corners[COR_RB] = iRB;
	corners[COR_LB] = iLB;

	// 가장 마지막으로 옴
	if (1 == corners[COR_RT] - corners[COR_LT])
		return S_OK;

	// 중심은 (LT + RB) / 2
	center = (corners[COR_LT] + corners[COR_RB]) >> 1;

	_uint iLC, iTC, iRC, iBC; // LeftCenter, TopCenter, RightCenter, BottomCenter
	iLC = (corners[COR_LT] + corners[COR_LB]) >> 1;
	iTC = (corners[COR_LT] + corners[COR_RT]) >> 1;
	iRC = (corners[COR_RT] + corners[COR_RB]) >> 1;
	iBC = (corners[COR_LB] + corners[COR_RB]) >> 1;

	children[COR_LT] = QuadTree::Create(corners[COR_LT], iTC, center, iLC);
	children[COR_RT] = QuadTree::Create(iTC, corners[COR_RT], iRC, center);
	children[COR_RB] = QuadTree::Create(center, iRC, corners[COR_RB], iBC);
	children[COR_LB] = QuadTree::Create(iLC, center, iBC, corners[COR_LB]);

	return S_OK;
}

void QuadTree::MakeNeighbors()
{
}

void QuadTree::Culling(const _float3* pVertexPositions, _uint* pIndices, _uint* pNumIndices, _fmatrix WorldMatrix)
{
	if (nullptr == children[COR_LT])
	{
		_uint		iIndices[] = {
			corners[COR_LT],
			corners[COR_RT],
			corners[COR_RB],
			corners[COR_LB],
		};

		_bool		isIn[4] = {
			gameInstance->IsInFrustumLocalSpace(XMLoadFloat3(&pVertexPositions[iIndices[0]])),
			gameInstance->IsInFrustumLocalSpace(XMLoadFloat3(&pVertexPositions[iIndices[1]])),
			gameInstance->IsInFrustumLocalSpace(XMLoadFloat3(&pVertexPositions[iIndices[2]])),
			gameInstance->IsInFrustumLocalSpace(XMLoadFloat3(&pVertexPositions[iIndices[3]]))
		};

		if (true == isIn[0] &&
			true == isIn[1] &&
			true == isIn[2])
		{
			pIndices[(*pNumIndices)++] = iIndices[0];
			pIndices[(*pNumIndices)++] = iIndices[1];
			pIndices[(*pNumIndices)++] = iIndices[2];
		}

		if (true == isIn[0] &&
			true == isIn[2] &&
			true == isIn[3])
		{
			pIndices[(*pNumIndices)++] = iIndices[0];
			pIndices[(*pNumIndices)++] = iIndices[2];
			pIndices[(*pNumIndices)++] = iIndices[3];
		}


		return;
	}


	_float		fRange = XMVectorGetX(XMVector3Length(XMLoadFloat3(&pVertexPositions[corners[COR_LT]]) - XMLoadFloat3(&pVertexPositions[center])));

	if (true == gameInstance->IsInFrustumLocalSpace(XMLoadFloat3(&pVertexPositions[center]), fRange))
	{
		for (size_t i = 0; i < COR_END; i++)
		{
			if (nullptr != children[i])
				children[i]->Culling(pVertexPositions, pIndices, pNumIndices, WorldMatrix);
		}
	}
}

_bool QuadTree::IsDraw(const _float3* pVertexPos, _fmatrix WorldMatrixInv)
{
	return false;
}

QuadTree* QuadTree::Create(_uint iLT, _uint iRT, _uint iRB, _uint iLB)
{
	QuadTree* pInstance = new QuadTree();

	if (FAILED(pInstance->Initialize(iLT, iRT, iRB, iLB)))
	{
		SHOW_ERROR_MESSAGE("Failed to Created : CQuadTree");
		SafeRelease(pInstance);
	}

	return pInstance;
}

void QuadTree::Free()
{
	__super::Free();

	for (auto& pChild : children)
		SafeRelease(pChild);

	SafeRelease(gameInstance);
}
