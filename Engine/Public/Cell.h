#pragma once
#include "BaseObject.h"
#include "VIBufferCell.h"

namespace Engine
{

	class VIBufferCell;

	class Cell final : public BaseObject
	{
	public:
		enum POINT { POINT_A, POINT_B, POINT_C, POINT_END };
		enum LINE { LINE_AB, LINE_BC, LINE_CA, LINE_END };

	public:
		Cell(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);

	public:
		HRESULT						Initialize(const _float3* pPoints, _int iIndex);

	public:
		_bool						IsInCell(_fvector vLocalPos, _int& iNeighborCellIndex, _float3& vNormal);
		_bool						IsInCell(_fvector vLocalPos, _int& iNeighborCellIndex);

		// Spawner에서 호출시 어떤 셀 안에 있는지 한번만 호출하는 함수
		_int						IsInCell(_fvector vLocalPos);


		_float3						GetPoint(POINT ePoint) const { return points[ePoint]; }
		void						SetNeighbor(LINE eLine, Cell* pNeighborCell) { neighborIndices[eLine] = pNeighborCell->index; }

	public:
		_bool						ComparePoints(const _float3& SrcPoint, const _float3& DstPoint);
		_float						ComputeCellHeight(_fvector vPosition);

	public:
		_int						GetCellIndex() { return index; }

#ifdef _DEBUG
		HRESULT						Render();
#endif

	private:
		ComPtr<ID3D11Device>		device;
		ComPtr<ID3D11DeviceContext>	deviceContext;

	private:
		_int						index = { -1 };
		_float3						points[POINT_END] = {};
		_int						neighborIndices[LINE_END] = { -1, -1, -1 };


#ifdef _DEBUG
		unique_ptr<VIBufferCell>	viBuffer;
#endif

	public:
		static shared_ptr<Cell>		Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, const _float3* pPoints, _int iIndex);
		~Cell() override;

	};

}