#pragma once
#include "Component.h"

namespace Engine
{

	class Cell;
	class Shader;

	class ENGINE_API Navigation final : public Component
	{
	public:
		typedef struct nav_desc
		{
			_int	iStartIndex = -1; // -1값도 사용하기 위한 목적으로 _int
			_float3	vWorldPos;
		} NAVIGATION_DESC;

	public:
		Navigation(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		Navigation(const Navigation& Prototype);

	public:
		virtual HRESULT					InitializePrototype(const _tchar* pNavigationDataFile);
		virtual HRESULT					Initialize(void* pArg);

	public:
		// Call-By-Value로 월드 행렬을 매틱 받아온다.
		virtual void					Update(_fmatrix WorldMatrix);


#ifdef _DEBUG

	public:
		virtual HRESULT					Render() override;

#endif

		// 특정 오브젝트의 월드 좌표를 받아와 이를 지형의 로컬좌표로 변환시켜 계산한다.
		// Cell 벗어났다면 false, Cell안이라면 true를 리턴
		_bool							IsInCell(_fvector vWorldPos, _fvector vLook, _float3& vSlidingDir);
		_bool							IsInCell(_fvector vWorldPos);
		_bool							IsInOtherCell(_fvector vWorldPos, _fvector vWorldSlidingDir, _float3& vResultDir);
		_vector							SetUpHeightOnNavigation(_fvector vPosition);
		_int							FindCellIndex(_fvector vPos);

	private:
		HRESULT							SetUpNeighbors();
		_float							ComputeCellHeight(_int iCellIndex, _fvector vPosition);	// 셀의 높이 계산하는 함수

	public:
		_int							GetCurrentCellIndex() { return currentCellIndex; }

	private:
		shared_ptr<Shader>				shader;

	private:
		vector<shared_ptr<Cell>>		cells;
		static _float4x4				worldMatrix;
		_int							currentCellIndex = -1;

	public:
		static unique_ptr<Navigation>	Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, const _tchar* pNavigationDataFile);
		virtual unique_ptr<Component>	Clone(void* pArg) override;
		~Navigation() override;
	};

}