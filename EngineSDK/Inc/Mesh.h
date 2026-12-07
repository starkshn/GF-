#pragma once
#include "VIBuffer.h"
#include "Model.h"
#include "Bone.h"
#include "Shader.h"

namespace Engine
{

	class Mesh final : public VIBuffer
	{
	public:
		Mesh(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);

	public:
		virtual HRESULT					InitializePrototype(Model::TYPE eModelType, Model* pModel, const aiMesh* pAIMesh, _fmatrix PreTransformMatrix);

		// NONANIM 초기화
		virtual HRESULT					InitializePrototype(const char* pMeshName, _int iMeshMaterialIndex, const vector<AI_NONANIM_VTX>& vecVtxInfos, const vector<AI_NONANIM_INDEX>& vecIndixesInfo);

		// ANIM 초기화
		virtual HRESULT					InitializePrototype(_fmatrix PreTransformMatrix, AI_ANIM_MESH_INFO AnimMeshInfo, vector<VTX_ANIMMESH>& vecVtxAnimMesh, vector<AI_NONANIM_INDEX>& vecAnimMeshIndex, vector<AI_BONEINDEX_OFFSETMATRX>& vecBoneIndexOffsetMatrix);


		virtual HRESULT					Initialize(void* pArg);


	public:
		HRESULT							ReadyVertexBufferForNonAnim(const aiMesh* pAIMesh, _fmatrix PreTransformMatrix);
		HRESULT							ReadyVertexBufferForAnim(const aiMesh* pAIMesh, Model* pModel);

	public:
		HRESULT							BindBoneMatrices(Shader* pShader, const _char* pConstantName, const vector<unique_ptr<Bone>>& Bones);


	public:
		// 내가 사용해야할 material 인덱스 리턴
		_uint							GetMaterialIndex() const { return materialIndex; }
		void							SetMaterialIndex(_uint iMaterialIndex) { materialIndex = iMaterialIndex ; }

		const _char*					GetMeshName() { return name; }

	public:
		_vector							FindHitPos(_fvector vOriginPos, _fvector vRayDir, _float fDist, _matrix WorldMatrix, _matrix PreTransformMatrix);


	private:
		_char							name[MAX_PATH] = "";
		_uint							materialIndex = {};	// 현재 이 Mesh가 사용해야할 material 인덱스 번호
		_uint							numBones = {};		// 현재 메쉬의 본 개수
		vector<_uint>					boneIndices;			// '이 모델을 구성하는 전체 뼈의 몇번째 뼈들이 이 메시에 영향을 주는거야?' 라는 정보를 저장


		_float4x4						boneMatrices[512];	// Shader 행렬에 던져줄 512개의 상태행렬을 멤버 변수로 담아둔다.
		vector<_float4x4>				boneOffsetMatrices;	// 모델은 다른데 같은 애니매이션을 사용해야하는 경우 보간값을 담고 있는 행렬


	private:
		vector<VTX_MESH>				vertices;
		vector<_uint>					indices;


	public:
		static shared_ptr<Mesh>			Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, Model::TYPE eModelType, Model* pModel, const aiMesh* pAIMesh, _fmatrix PreTransformMatrix);

		// NONANIM Create
		static shared_ptr<Mesh>			Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, const char* pMeshName, _int iMeshMaterialIndex, const vector<AI_NONANIM_VTX>& vecVtxInfos, const vector<AI_NONANIM_INDEX>& vecFacesInfo);

		// ANIM 초기화
		static shared_ptr<Mesh>			Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, _fmatrix PreTransformMatrix, AI_ANIM_MESH_INFO AnimMeshInfo, vector<VTX_ANIMMESH>& vecVtxAnimMesh, vector<AI_NONANIM_INDEX>& vecAnimMeshIndex, vector<AI_BONEINDEX_OFFSETMATRX>& vecBoneIndexOffsetMatrix);

		virtual unique_ptr<Component>	Clone(void* pArg) override;
		~Mesh() override;
	};

}