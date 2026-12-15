#pragma once
#include "Component.h"

// Transform의 경우 객체 생성시 강제로 Transform Com를 가지고 있게 할 것이다.
//
// 기능
// - 객체의 월드 상태(m_WorldMatrix)를 표현한다
// - 객체의 월드 상태 변환의 기능을 수행한다. ex) 앞으로 간다, 회전한다, 바라본다.
// - 월드행렬을 정점에게 적용할 수 있도록 shader로 월드행렬을 던지는 기능을 수행한다.


namespace Engine
{

	class Shader;
	class Navigation;

	class ENGINE_API Transform final : public Component
	{
	public:
		enum STATE {STATE_RIGHT, STATE_UP, STATE_LOOK, STATE_POS, STATE_END, };
		typedef struct TransformDesc
		{
			_float	fSpeedPerSec{};
			_float	fRotSpeedPerSec{};
		} TRANSFORM_DESC;
		Transform(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		Transform(const Transform& Prototype);
		virtual ~Transform() override = default;
		static unique_ptr<Transform>	Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		virtual unique_ptr<Component>	Clone(void* pArg) override;
		virtual HRESULT					InitializePrototype();
		virtual HRESULT					Initialize(void* pArg);
		void							SetTransformState(STATE eState, _fvector vState)
		{
			XMStoreFloat4((_float4*)&worldMatrix.m[eState], vState);
		}
		_float3							ComputeScaled();
		HRESULT							BindShaderResource(Shader* pShader, const _char* pConstantName);
		void							Scaling(_float fX, _float fY, _float fZ);
		void							SetSpeed(_float fSP) { spPerSec = fSP; }
		void							SetRotationSpeed(_float fSP) { rotSPPerSec = fSP; }
		void							GoFoward(_float fTimeDelta, Navigation* pNav = nullptr);
		void							GoBackward(_float fTimeDelta, Navigation* pNav = nullptr);
		void							GoLeft(_float fTimeDelta, Navigation* pNav = nullptr);
		void							GoRight(_float fTimeDelta, Navigation* pNav = nullptr);
		void							GoRightFoward(_float fTimeDelta, Navigation* pNav = nullptr);
		void							GoLeftFoward(_float fTimeDelta, Navigation* pNav = nullptr);
		void							GoRightBack(_float fTimeDelta, Navigation* pNav = nullptr);
		void							GoLeftBack(_float fTimeDelta, Navigation* pNav = nullptr);
		void							LookAt(_fvector vAt); // vAt을 바라보는 함수
		void							Turn(_fvector vAxis, _float fTimeDelta); // 기존 회전을 기준으로 추가로 정해진 속도로 회전한다.
		void							Rotation(_fvector vAxis, _float fRadian); // 항등 상태를 기준으로 지정한 각도로 회전한다.
		// For Tool_Camera
		void							GoUp(_float fTimeDelta);
		void							GoDown(_float fTimeDelta);
		// XMLoadFloat4x4 반환 타입에 __vectorcall이 붙어 있는데 해당 함수 호출 규칙은 가능한 경우 함수에 대한 인수를 레지스터에 전달 하도록 지정하는 호출 규약이다.
		// https://learn.microsoft.com/ko-kr/cpp/cpp/vectorcall?view=msvc-170
		_vector							GetTransformState(STATE eState) { return XMLoadFloat4x4(&worldMatrix).r[eState]; }
		_matrix							GetWorldMatrix() { return XMLoadFloat4x4(&worldMatrix); }
		const _float4x4*				GetWorldMatrixPtr() { return &worldMatrix; }
		_matrix							GetWorldMatrixInv() { return XMMatrixInverse(nullptr, XMLoadFloat4x4(&worldMatrix)); }
#ifdef _DEBUG
		void							SetDebugSliding(bool enabled) { debugSliding = enabled; }
#endif
		void							FindPositionOnNavigation(_fvector vDir, Navigation* pNav, _float fTimeDelta);
		_float4x4						GetWorldMatrixToolCam() { return worldMatrix; }
		_float							GetSpeed() { return spPerSec; }

	private:
		// row major 방식 openGL은 col major이다.
		_float4x4						worldMatrix;			// _float4x4 typedef 걸려 있긴 한데 해당 자료형은 행렬 곱셈등을 지원 X
		_float							spPerSec = 0.f;		// 초당 속도
		_float							rotSPPerSec = 0.f;	// 초당 회전 속도
#ifdef _DEBUG
		bool							debugSliding = true;
#endif
	};

}
