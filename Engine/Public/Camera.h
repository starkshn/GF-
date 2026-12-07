#pragma once
#include "GameObject.h"

namespace Engine
{

	class ENGINE_API Camera abstract : public GameObject
	{
	public:
		typedef struct camera_desc : public GameObject::GAMEOBJECT_DESC
		{
			_float3	vEye{};
			_float3	vAt{};

			_float	fFovY{ 0.f };
			_float	fAspectRatio{ 0.f };
			_float	fNear{ 0.f };
			_float	fFar{ 0.f };
		} CAMERA_DESC;

	public:
		Camera(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		Camera(const Camera& Prototype);

	public:
		virtual HRESULT					InitializePrototype();
		virtual HRESULT					Initialize(void* pArg);
		virtual void					PriorityUpdate(_float fTimeDelta);
		virtual void					Update(_float fTimeDelta);
		virtual void					LateUpdate(_float fTimeDelta);
		virtual HRESULT					Render();

	protected:
		/* 만들어낸 뷰, 투영 변환 행렬들을 파이프라인 클래스에 저장하겠다. .*/
		/* 뷰, 투영 행렬들을 만들어내기 위한 데이터들을 보관해서 각 행렬들을 만드는 기능을 수행해주자. */
		/* 뷰 -> Transform이 대체하고 있다. */
		/* 투영 -> x */

		_float							fovy = { 0.f };
		_float							aspect = { 0.f };
		_float							nearPlane = { 0.f };
		_float							farPlane = { 0.f };

	protected:
		void							Compute_PipeLine_Matrices();


	public:
		virtual shared_ptr<GameObject>	Clone(void* pArg) abstract;
		~Camera() override;
	};

}