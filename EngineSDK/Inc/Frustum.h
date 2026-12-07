#pragma once
#include "BaseObject.h"

namespace Engine
{

	class GameInstance;

	class Frustum final : public BaseObject
	{
	public:
		Frustum();

	public:
		HRESULT						Initialize();

		void						Update();

		// 특정 오브젝트의 로컬로 변환하기 위해 필요에 따라 호출되는 함수
		void						TransformToLocalSpace(_matrix WorldMatrix);


		_bool						IsInWorldSpace(_fvector vWorldPos, _float fRange = 0.f);
		_bool						IsInLocalSpace(_fvector vLocalPos, _float fRange = 0.f);
	
	private:
		GameInstance*				gameInstance = nullptr;
		_float3						points[8] = {};
		_float3						pointsInWorld[8] = {};
		_float4						planesInWorld[6] = {};
		_float4						planesInLocal[6] = {};

	private:
		void						MakePlanes(const _float3* pPoints, _Out_ _float4* pPlanes);

	public:
		static unique_ptr<Frustum>	Create();
		~Frustum() override;
	};

}