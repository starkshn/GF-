#pragma once
#include "BaseObject.h"

// assimp에서는 뼈의 정보를 세가지 타입으로 제공한다.
// aiNode, aiBone, aiAnimLoad

namespace Engine
{

	class Bone final : public BaseObject
	{
	public:
		Bone(ID3D11Device* pDevivce, ID3D11DeviceContext* pContext);
		Bone();

	public:
		HRESULT						Initialize(const aiNode* pAINode, _int iParentBoneIndex);
		HRESULT						Initialize(const _char* szBoneName, _int iParentIndex, _fmatrix TransformMatrix, _fmatrix CombinedMatrix);

		// 본들의 경우 가장 최 상단의 부모에 PreTransformMatrix를 곱해주면 자식들은 이에 영향을 받아 양의 Z축으로 회전해 있을 것이다.
		void						UpdateCombinedTransformationMatrix(const vector<unique_ptr<Bone>>& Bones, _fmatrix PreTransformMatrix);

	public:
		const _char*				GetName() const { return boneName; }
		const _int					GetParentIndex() { return parentBoneIndex; }
		_matrix						GetCombinedTransformationMatrix() const { return XMLoadFloat4x4(&combineTransfomationMatrix); }
		const _float4x4*			GetCombinedTransformMatrixFloat4x4() const { return &combineTransfomationMatrix; }
		void						SetTransformationMatrix(_fmatrix TransformationMatrix) { XMStoreFloat4x4(&transformaionMatrix, TransformationMatrix); }
		void						SetTransformMatrixRightVector(_fvector vRight);

	public:
		_float4x4*					GetTransformationMatrix() { return &transformaionMatrix; }

	private:
		_char						boneName[MAX_PATH] = {};			// CBone의 이름(CMesh에서 찾는 기준이 된다)
		_float4x4					transformaionMatrix = {};				// 부모를 기준으로 한 나의 로컬 변환 행렬이다. (== 로컬 변환 행렬)
		_float4x4					combineTransfomationMatrix = {};		// 나의 '로컬 변환 행렬' * '부모의 로컬 변환 행렬'
		_int						parentBoneIndex = -1;				// 부모의 인덱스 번호

	public:
		static unique_ptr<Bone>		Create(ID3D11Device* pDevivce, ID3D11DeviceContext* pContext, const aiNode* pAINode, _int iParentBoneIndex);
		static unique_ptr<Bone>		Create(const _char* szBoneName, _int iParentIndex, _fmatrix TransformMatrix, _fmatrix CombinedMatrix);
		virtual unique_ptr<Bone>	Clone();
		~Bone() override;
	};

}