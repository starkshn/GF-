#include "Bone.h"

Bone::Bone(ID3D11Device* pDevivce, ID3D11DeviceContext* pContext)
{
	SafeAddRef(pDevivce);
	SafeAddRef(pContext);
}

Bone::Bone()
{
	
}

HRESULT Bone::Initialize(const aiNode* pAINode, _int iParentBoneIndex)
{
	// 현재 본의 이름을 저장해둔다.
	strcpy_s(boneName, pAINode->mName.data);

	// 각 본들의 초기 행렬들을 구성해준다.
	memcpy(&transformaionMatrix, &pAINode->mTransformation, sizeof(_float4x4));

	// Assimp에서 초기 행렬은 col-major롤 들어가있으니 이를 전치시켜서 다시 m_TransformaionMatrix(로컬 변환 행렬)을 구성한다.
	XMStoreFloat4x4(&transformaionMatrix, XMMatrixTranspose(XMLoadFloat4x4(&transformaionMatrix)));
	XMStoreFloat4x4(&combineTransfomationMatrix, XMMatrixIdentity());

	parentBoneIndex = iParentBoneIndex;

	return S_OK;
}

// .dat로 부터 데이터 읽는경우 초기화 함수
HRESULT Bone::Initialize(const _char* szBoneName, _int iParentIndex, _fmatrix TransformMatrix, _fmatrix CombinedMatrix)
{
	strcpy_s(boneName, szBoneName);

	XMStoreFloat4x4(&transformaionMatrix, TransformMatrix);			// 저장된 행렬을 바로 저장
	XMStoreFloat4x4(&combineTransfomationMatrix, CombinedMatrix);		// 아마 항등임
	parentBoneIndex = iParentIndex;
	return S_OK;	
}

void Bone::UpdateCombinedTransformationMatrix(const vector<Bone*>& Bones, _fmatrix PreTransformMatrix)
{
	if (-1 == parentBoneIndex)
	{
		XMStoreFloat4x4(&combineTransfomationMatrix, XMLoadFloat4x4(&transformaionMatrix) * PreTransformMatrix);
		return;
	}

	XMStoreFloat4x4(&combineTransfomationMatrix, XMLoadFloat4x4(&transformaionMatrix) * XMLoadFloat4x4(&Bones[parentBoneIndex]->combineTransfomationMatrix));
}

void Bone::SetTransformMatrixRightVector(_fvector vRight)
{
	_float4 vRightVector;
	XMStoreFloat4(&vRightVector, vRight);
	memcpy(&transformaionMatrix._11, &vRightVector, sizeof(_float4));
}


Bone* Bone::Create(ID3D11Device* pDevivce, ID3D11DeviceContext* pContext, const aiNode* pAINode, _int iParentBoneIndex)
{
	Bone* pInstance = new Bone(pDevivce, pContext);

	if (FAILED(pInstance->Initialize(pAINode, iParentBoneIndex)))
	{
		SHOW_ERROR_MESSAGE("Failed to Created : CBone");
		SafeRelease(pInstance);
	}
	return pInstance;
}


Bone* Bone::Create(const _char* szBoneName, _int iParentIndex, _fmatrix TransformMatrix, _fmatrix CombinedMatrix)
{
	Bone* pInstance = new Bone();

	if (FAILED(pInstance->Initialize(szBoneName, iParentIndex, TransformMatrix, CombinedMatrix)))
	{
		SHOW_ERROR_MESSAGE("Failed to Created : CBone");
		SafeRelease(pInstance);
	}
	return pInstance;
}


Bone* Bone::Clone()
{
	return new Bone(*this);
}

void Bone::Free()
{
	__super::Free();
}
