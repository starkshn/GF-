#include "Bone.h"

#pragma push_macro("new")
#undef new
#include "assimp/scene.h"
#pragma pop_macro("new")

Bone::Bone(ID3D11Device* pDevivce, ID3D11DeviceContext* pContext)
{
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

void Bone::UpdateCombinedTransformationMatrix(const vector<unique_ptr<Bone>>& Bones, _fmatrix PreTransformMatrix)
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

unique_ptr<Bone> Bone::Create(ID3D11Device* pDevivce, ID3D11DeviceContext* pContext, const aiNode* pAINode, _int iParentBoneIndex)
{
	auto pInstance = make_unique<Bone>(pDevivce, pContext);

	if (FAILED(pInstance->Initialize(pAINode, iParentBoneIndex)))
	{
		SHOW_ERROR_MESSAGE("Failed to Created : CBone");
		return nullptr;
	}
	return pInstance;
}

unique_ptr<Bone> Bone::Create(const _char* szBoneName, _int iParentIndex, _fmatrix TransformMatrix, _fmatrix CombinedMatrix)
{
	auto pInstance = make_unique<Bone>();

	if (FAILED(pInstance->Initialize(szBoneName, iParentIndex, TransformMatrix, CombinedMatrix)))
	{
		SHOW_ERROR_MESSAGE("Failed to Created : CBone");
		return nullptr;
	}
	return pInstance;
}

unique_ptr<Bone> Bone::Clone()
{
	return make_unique<Bone>(*this);
}

Bone::~Bone() = default;
