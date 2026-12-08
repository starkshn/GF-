#pragma once

struct aiScene;
struct aiNode;

#pragma push_macro("new")
#undef new
#include "assimp/Importer.hpp"
#include "assimp/material.h"
#pragma pop_macro("new")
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
		Model(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		Model(const Model& Prototype);
		~Model() override;
		static unique_ptr<Model>									Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, TYPE eModelType, const _char* pModelFilePath, _fmatrix PreTransformMatrix, const vector<_int>& UselessAnimIndex, _bool bIsPlayer = false, _bool bReadFromFile = false, _bool bReverseLoad = false, string strName = "");
		virtual unique_ptr<Component>								Clone(void* pArg) override;
		Model&														operator=(const Model&) = delete;
		virtual HRESULT												InitializePrototype(TYPE eModelType, const _char* pModelFilePath, _fmatrix PreTransformMatrix, const vector<_int>& UselessAnimIndex, _bool bisPlayer = false, _bool bReadFromFile = false, _bool bReverseLoad = false, string strName = "");
		virtual HRESULT												Initialize(void* pArg) override;
		HRESULT														Render(_uint iMeshIndex);
		_bool														UpdateAnimation(_float fTimeDelta, _bool bIsPlayer = false); // 현재 재생중인지 아닌지를 반환한다.
		HRESULT														LoadDatFile(const _char* pModelFilePath, TYPE eModelType, const vector<_int>& UselessAnimIndex, _fmatrix PreTransformMatrix, _bool bIsPlayer = false, _bool bReverseLoad = false);
		HRESULT														LoadAnimFile(LOADANIMTYPE eType, string strModelNameFrom);
		// Biding Resources
		HRESULT														BindBoneMatrices(Shader* pShader, const _char* pConstantName, _uint iMeshIndex);
		HRESULT														BindMaterial(Shader* pShader, const _char* pConstantName, _uint iMeshIndex, aiTextureType eType, _uint iTextureIndex = 0);
		// Animations
		void														ResetInterpolation() { interpolateAnimation = false; }
		void														ResetAnimationTrackPosition(_uint iAnimationIndex) { animations[iAnimationIndex]->ResetTrackPosition(); }
		void														ResetCurAnimation() { animations[curAnimIndex]->ResetAnimation(); }	// 애니매이션 재생시 CurTrackPos를 처음으로 보낸다.
		void														ResetAnimation(_uint iIndex) { animations[iIndex]->ResetAnimation(); }	// 애니매이션 재생시 CurTrackPos를 처음으로 보낸다.
		void														SetTransformationMatriciesFirstTime(_uint iTargetAnimationIndex, _float fTimeDelta = 0.1f);					// 겜 처음 시작시 모델이 뭉그러지는 것을 방지하는 함수
		void														SetupAnimation(_uint iAnimIndex, Animation::PLAY_TYPE eType) { curAnimIndex = iAnimIndex; animations[curAnimIndex]->SetPlayType(eType); }
		void														SetAnimationName(_uint iAnimIndex, string strName);
		void														SetCurAnimationIndex(_int iAnimIndex);
		void														SetAnimationPlayType(Animation::PLAY_TYPE eType) { animations[curAnimIndex]->SetPlayType(eType); }
		void														SetInterpolationAnimationIndex(_int iFrom, _int iTo);
		void														SetLockAnim()  { lockAnimation = true; }
		void														ReleaseLockAnim();
		void														SetInterpolationWithSameAnim();
		// Model
		TYPE														GetModelType() { return modelType; }
		string														GetModelName() { return modelName; }
		// Bones
		_uint														GetBoneIndex(const _char* pBoneName) const;
		const _float4x4*											GetBoneCombinedMatrix(const _char* pTargetBoneName) const;
		Bone*														GetBone(const _char* pTargetBoneName);
		// Meshes
		_uint														GetNumMeshes() const { return numMeshes; }
		Animation*													GetAnimation(_int iAnimIndex);
		string														GetAnimationName(_uint iAnimIndex) { return animations[iAnimIndex]->GetAnimationName(); }
		_int														GetNumAnimations() { return numAnimations; }
		_int														GetCurAnimationIndex() { return curAnimIndex; }
		_int														GetNextValidAnimationIndex();	// 유효한 다음 애니매이션 인덱스 반환
		_int														GetPrevValidAnimationIndex();	// 유요한 이전 애니매이션 인덱스 반환
		const vector<unique_ptr<Bone>>&								GetBoneVector() { return bones; }
		_bool														IsAnimationPlaying()
		{
			return animations[curAnimIndex]->IsAnimationPlaying();
		}
		// Map Tool에서 NavMesh찍을대 사용하는 함수
		_vector														FindHitPos(_fvector vOriginPos, _fvector vRayDir, _float fDist, _matrix WorldMatrix);
		string														GetAlertPointSoundName() { return animations[curAnimIndex]->GetAlertPointSoundName(); }

	private:
		_bool														InterpolateAnimation(_float fTimeDelta, _bool bIsPlayer = false); // 애니매이션 선형보간 함수
		HRESULT														ReadyMeshes();
		HRESULT														ReadyMaterials(const _char* pModelFilePath, _bool bIsPlayer = false);
		HRESULT														ReadyBones(const aiNode* pNode, _int iParentBoneIndex);
		HRESULT														ReadyAnimations();

	public:
		_bool														InterpolationwithSameAnim = false;

	private:
		Assimp::Importer											importer;
		const aiScene*												aiScene = nullptr;
		TYPE														modelType = TYPE_END;
		string														modelName;
		vector<unique_ptr<Bone>>									bones;
		vector<unique_ptr<Bone>>									tempOriginBones;
		_uint														numMeshes = 0;
		vector<shared_ptr<Mesh>>									meshes;
		_uint														numMaterials = {};
		vector<vector<vector<ComPtr<ID3D11ShaderResourceView>>>>	materials;
		_int														curAnimIndex = {};
		_int														numAnimations = {};
		vector<unique_ptr<Animation>>								animations;
		_bool														isLoop = false;
		_bool														isFinisedAnim = false;
		_bool														isPlayingAnim = false;
		_bool														isInterpolationing = false;
		_float4x4													preTransformMatrix = {};		// 모델을 양의 Z축으로 돌리기 위한 행렬
		_bool														interpolateAnimation = false;
		_int														interpolateFromIndex = 0;
		_int														interpolateToIndex = 0;
		_bool														lockAnimation = false;
	};

}
