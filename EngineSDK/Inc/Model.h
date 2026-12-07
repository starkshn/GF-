#pragma once
#include "Component.h"
#include "Animation.h"
#include "Bone.h"

namespace Engine
{

	class Mesh;
	class Shader;
	class Bone;

	class ENGINE_API Model final : public Component
	{
	public:
		enum TYPE { TYPE_NONANIM, TYPE_ANIM, TYPE_END, };



	public:
		Model(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		Model(const Model& Prototype);
		Model&														operator=(const Model&) = delete;

	public:
		virtual HRESULT												InitializePrototype(TYPE eModelType, const _char* pModelFilePath, _fmatrix PreTransformMatrix, const vector<_int>& UselessAnimIndex, _bool bisPlayer = false, _bool bReadFromFile = false, _bool bReverseLoad = false, string strName = "");
		virtual HRESULT												Initialize(void* pArg) override;
		HRESULT														Render(_uint iMeshIndex);
		_bool														UpdateAnimation(_float fTimeDelta, _bool bIsPlayer = false); // 현재 재생중인지 아닌지를 반환한다.

	private:
		_bool														InterpolateAnimation(_float fTimeDelta, _bool bIsPlayer = false); // 애니매이션 선형보간 함수

	public:
		HRESULT														LoadDatFile(const _char* pModelFilePath, TYPE eModelType, const vector<_int>& UselessAnimIndex, _fmatrix PreTransformMatrix, _bool bIsPlayer = false, _bool bReverseLoad = false);
		HRESULT														LoadAnimFile(LOADANIMTYPE eType, string strModelNameFrom);


		// Biding Resources
	public:
		HRESULT														BindBoneMatrices(Shader* pShader, const _char* pConstantName, _uint iMeshIndex);
		HRESULT														BindMaterial(Shader* pShader, const _char* pConstantName, _uint iMeshIndex, aiTextureType eType, _uint iTextureIndex = 0);


		// Model
	public:
		TYPE														GetModelType() { return modelType; }
		string														GetModelName() { return modelName; }

		// Bones
	public:
		_uint														GetBoneIndex(const _char* pBoneName) const;
		const _float4x4*											GetBoneCombinedMatrix(const _char* pTargetBoneName) const;
		Bone*														GetBone(const _char* pTargetBoneName);


		// Meshes
	public:
		_uint														GetNumMeshes() const { return numMeshes; }


		// Animations
	public:
		void														ResetInterpolation() { interpolateAnimation = false; }
		void														ResetAnimationTrackPosition(_uint iAnimationIndex) { animations[iAnimationIndex]->ResetTrackPosition(); }
		void														ResetCurrentAnimation() { animations[currentAnimIndex]->ResetAnimation(); }	// 애니매이션 재생시 CurTrackPos를 처음으로 보낸다.
		void														ResetAnimation(_uint iIndex) { animations[iIndex]->ResetAnimation(); }	// 애니매이션 재생시 CurTrackPos를 처음으로 보낸다.

		void														SetTransformationMatriciesFirstTime(_uint iTargetAnimationIndex, _float fTimeDelta = 0.1f);					// 겜 처음 시작시 모델이 뭉그러지는 것을 방지하는 함수
		void														SetupAnimation(_uint iAnimIndex, Animation::PLAY_TYPE eType) { currentAnimIndex = iAnimIndex; animations[currentAnimIndex]->SetPlayType(eType); }
		void														SetAnimationName(_uint iAnimIndex, string strName);
		void														SetCurrentAnimationIndex(_int iAnimIndex);
		void														SetAnimationPlayType(Animation::PLAY_TYPE eType) { animations[currentAnimIndex]->SetPlayType(eType); }
		void														SetInterpolationAnimationIndex(_int iFrom, _int iTo);

		Animation*													GetAnimation(_int iAnimIndex);
		string														GetAnimationName(_uint iAnimIndex) { return animations[iAnimIndex]->GetAnimationName(); }
		_int														GetNumAnimations() { return numAnimations; }
		_int														GetCurrentAnimationIndex() { return currentAnimIndex; }
		_int														GetNextValidAnimationIndex();	// 유효한 다음 애니매이션 인덱스 반환
		_int														GetPrevValidAnimationIndex();	// 유요한 이전 애니매이션 인덱스 반환
		const vector<unique_ptr<Bone>>&								GetBoneVector() { return bones; }

		_bool														IsAnimationPlaying()
		{
			return animations[currentAnimIndex]->IsAnimationPlaying();
		}

	public:
		void														SetLockAnim()  { lockAnimation = true; }
		void														ReleaseLockAnim();

	public:
		// Map Tool에서 NavMesh찍을대 사용하는 함수
		_vector														FindHitPos(_fvector vOriginPos, _fvector vRayDir, _float fDist, _matrix WorldMatrix);

	public:
		string														GetAlertPointSoundName() { return animations[currentAnimIndex]->GetAlertPointSoundName(); }

	public:
		void														SetInterpolationWithSameAnim();
		_bool														InterpolationwithSameAnim = false;

	private:
		Assimp::Importer											importer;
		const aiScene*												aiScene = nullptr;
		TYPE														modelType = TYPE_END;
		string														modelName;

	private:
		vector<unique_ptr<Bone>>									bones;
		vector<unique_ptr<Bone>>									tempOriginBones;

	private:
		_uint														numMeshes = 0;
		vector<shared_ptr<Mesh>>									meshes;

	private:
		_uint														numMaterials = {};
		vector<vector<vector<ComPtr<ID3D11ShaderResourceView>>>>	materials;

	private:
		_int														currentAnimIndex = {};
		_int														numAnimations = {};
		vector<unique_ptr<Animation>>								animations;
		_bool														isLoop = false;
		_bool														isFinisedAnim = false;

		_bool														isPlayingAnim = false;
		_bool														isInterpolationing = false;

	private:
		_float4x4													preTransformMatrix = {};		// 모델을 양의 Z축으로 돌리기 위한 행렬

	private:
		_bool														interpolateAnimation = false;
		_int														interpolateFromIndex = 0;
		_int														interpolateToIndex = 0;

	private:
		_bool														lockAnimation = false;

	private:
		HRESULT														ReadyMeshes();
		HRESULT														ReadyMaterials(const _char* pModelFilePath, _bool bIsPlayer = false);
		HRESULT														ReadyBones(const aiNode* pNode, _int iParentBoneIndex);
		HRESULT														ReadyAnimations();

	public:
		static unique_ptr<Model>									Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, TYPE eModelType, const _char* pModelFilePath, _fmatrix PreTransformMatrix, const vector<_int>& UselessAnimIndex, _bool bIsPlayer = false, _bool bReadFromFile = false, _bool bReverseLoad = false, string strName = "");
		virtual unique_ptr<Component>								Clone(void* pArg) override;
		~Model() override;
	};

}