#include "Camera.h"
#include "GameInstance.h"

Camera::Camera(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: 
	GameObject(pDevice, pContext)
{
}

Camera::Camera(const Camera& Prototype)
	:
	GameObject(Prototype)
{
}

HRESULT Camera::InitializePrototype()
{
	return S_OK;
}

HRESULT Camera::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg)))
		return E_FAIL;

	CAMERA_DESC* pDesc = static_cast<CAMERA_DESC*>(pArg);

	// 뷰 스페이스 변환 행렬에 대한 Transform 동기화 작업 진행
	if (nullptr != transformCom)
	{
		// Set_State는 분명 XMVECTOR(_vector)를 받아주고 있다.
		// 근데 여기서 w 성분이 0인채로 넘기면 안된다. -> 위치이기 때문에 W 성분을 1로 채우고 넘기기 위하여 XMVectorSetW사용.
		transformCom->SetTransformState(Transform::STATE_POS, XMVectorSetW(XMLoadFloat3(&pDesc->vEye), 1.f));
		
		// 위치(vEye)를 먼저 잡아주고 LookAt을 호출해야한다(회전)
		transformCom->LookAt(XMVectorSetW(XMLoadFloat3(&pDesc->vAt), 1.f));
	}

	fovy = pDesc->fFovY;
	aspect = pDesc->fAspectRatio;
	nearPlane = pDesc->fNear;
	farPlane = pDesc->fFar;

	return S_OK;
}

void Camera::PriorityUpdate(_float fTimeDelta)
{
}

void Camera::Update(_float fTimeDelta)
{
}

void Camera::LateUpdate(_float fTimeDelta)
{
}

HRESULT Camera::Render()
{
	return S_OK;
}

void Camera::Compute_PipeLine_Matrices()
{
	// 뷰 스페이스 변환 행렬을 넘겨준다.
	// 현재 카메라의 월드 변환 행렬의 '역행렬'이 뷰스페이스 변환 행렬이다.
	gameInstance->SetTransformMatrix(CameraMatrices::DTS::D3DTS_VIEW, transformCom->GetWorldMatrixInv());
	gameInstance->SetTransformMatrix(CameraMatrices::DTS::D3DTS_PROJ, XMMatrixPerspectiveFovLH(fovy, aspect, nearPlane, farPlane));
}

void Camera::Free()
{
	__super::Free();
}
