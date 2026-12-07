#pragma once
#include "ToolDefines.h"
#include "Level.h"
#include "ToolMainCamera.h"
#include "ColBoundingBox.h"
#include "Model.h"
#include <filesystem>
#include "Bone.h"
#include "GameObject.h"
#include "CellLine.h"
#include "ToolStage01.h"

namespace Tool
{

	class TempWater;
	class BaseObject;
	class ToolTerrain;
	class ColFloor;


	struct BONE
	{
		string			strName;
		vector<BONE>	Child;
	};

	struct RUL
	{
		_float3	vRight;
		_float3	vUp;
		_float3	vLook;
		_float3	vPos;
	};


	class LevelTool final : public Level
	{
	public:
		enum PICKING_TYPE
		{
			PICK_NONE,

			PICK_SOMTHING,
			PICK_SPAWN,

			PICK_END,
		};

		enum SPAWN_TPYE
		{
			SPAWN_NONE,
			SPAWN_TEMP_CUBE,
			SPAWN_DEFAULT_MONSTER_01,
			SPAWN_DEFAULT_MONSTER_02,
			SPAWN_DEFAULT_MONSTER_03,
			SPAWN_BOSS,

			SPAWN_END,
		};

		enum ANIM_NAME_TYPE
		{
			ANIM_IDLE,
			ANIM_WALK,
			ANIM_PUT,
			ANIM_DRAW,
			ANIM_JUMP,
			ANIM_HOME,
			ANIM_TEST,
			ANIM_END,
		};

		enum CELL_CLICK_COUNT
		{
			FIRST,
			SECOND,
			THIRD,
			CL_END,
		};

	

	public:
		LevelTool(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);

	public:
		virtual HRESULT					Initialize() override;
		virtual void					Update(const _float& fTimeDelta) override;
		virtual HRESULT					Render() override;


	public:
		void							CharToWChar(const _char* pStrInput, _tchar* pStrOutput)
		{
			_int iLen = MultiByteToWideChar(CP_ACP, 0, pStrInput, -1, NULL, NULL);
			MultiByteToWideChar(CP_ACP, 0, pStrInput, static_cast<_int>(strlen(pStrInput) + 1), pStrOutput, iLen);
		}

		void							WCharToChar(const _tchar* pStrInput, _char* pStrOutput)
		{
			_int iLen = WideCharToMultiByte(CP_ACP, 0, pStrInput, -1, NULL, 0, NULL, NULL);
			WideCharToMultiByte(CP_ACP, 0, pStrInput, -1, pStrOutput, iLen, 0, 0);
		}

		// 뼈정보 읽고 렌더 & 애니매이션 툴 관련 함수들
	public:
		string							ReadBoneHierachyFromXML(const _char* pFilePath, BONE& pRootBone);
		void							ParseBoneElement(tinyxml2::XMLElement* pElement, BONE& parentBone);
		void							RenderPlayerAnimInfo();
		void							ShowBoneHierarchy();
		void							RenderBones(const BONE& bone, string strRootBoneName);
		void							RenderAnimTool();

		HRESULT							OpenKeyFrameDialog(ANIM_NAME_TYPE eAnimType);
		HRESULT							SaveAnimationKeyFrame(const _char* pFilePath, string strSavefileName, ANIM_NAME_TYPE eAnimType);

		void							SetRightUpLookPosFromTransformationMatrix(_float3& vRight, _float3& vUp, _float3& vLook, _float3& vPos, const _fmatrix& TransformationMatrix);
		void							CreateRotationQuaternion(const _float3& vRight, const _float3& vUp, const _float3& vLook, _float4& vRotation);

	private:
		HRESULT							ReadyLights();
		HRESULT							Ready_Layer_Test_Camera(const _wstring& strLayerTag);
		HRESULT							ReadyLayerMainCamera(const _wstring& strLayerTag);
		HRESULT							ReadyLayerTempWater(const _wstring& strLayerTag);
		HRESULT							ReadyLayerTerrain(const _wstring& strLayerTag);

		// 충돌 기반이 되는 CColFloor Layer
	private:
		HRESULT							ReadyLayerColFloor(const _wstring& strLayerTag);
		HRESULT							ReadyLayerStages(const _wstring& strLayerTag);
		HRESULT							ReadyLayerTestModel(const _wstring& strLayerTag);
		HRESULT							ReadyLayerDefaultMonster01(const _wstring& strLayerTag);
		HRESULT							ReadyLayerToolPlayer(const _wstring& strLayerTag);
		HRESULT							ReadyLayerCellLine(const _wstring& strLayerTag);
		HRESULT							ReadyLayerParticles(const _wstring& strLayerTag);

	public:
		void							Cal_RayDirAndRayOriginPos(_int iScreenX, _int iScreenY, _vector& vRayDirection, _vector& vRayOriginPos);
		_bool							Picking(PICKING_TYPE ePickType, SPAWN_TPYE eSpawnType, _int iScreenX, _int iScreenY, _float4& vPickPos, _float& fDistance);

	private:
		void							ResetVtxCnt(_int iCntX, _int iCntZ);

		// IMGUI
	private:
		void							Initialize_IMGUI();
		void							Render_IMGUI();
		void							Render_Camera_Pos();
		void							Render_TempWater();
		void							Render_Picking_Info();
		void							Reset_Picking_Info();
		void							RenderPickedObjectAnimInfo();

		void							RenderSpawnTriggerInfo();
		void							RenderInterMoveInfo();

	private:
		void							AttachPlayerToCamera();
		void							DetachPlayerFromCamera();

	public:
		void							Set_Current_Picking_Object(GameObject* pObj);


		// NAV
	private:
		void							PickCellLines();
		void							RenderCellLine();
		CellLine*						CreateCellLine();
		void							FindClosetCellPos(_float4& vSrc);
		_bool							IsLeftHandedCross();
		HRESULT							ExportNavMesh();
		void							ResetCellLine();


	private:
		_vector							MeshPicking(_int iScreenX, _int iScreenY, _float4& vPickPos, _float& fDistance);
	
		// Monster Bones
	private:
		void							RenderMonsterBonesFromXML();

	private:
		void							SaveAABBInfo();

	private:
		void							SaveCurrentSpawnTriggerInfo();
		void							SaveMoveEndPosInfo();

	private:
		GameObject*						obj = nullptr;
		ToolMainCamera*					cam = nullptr;

		// Terrain
	private:
		ToolTerrain*					terrain = nullptr;

		// Picking Object
	private:
		shared_ptr<ColFloor>			colFloor = nullptr;
		Transform*						colFloorTransform = nullptr;

		ColBoundingBox*					colFloorBoundingBox = nullptr;

		_bool							notPicking = true;
		_bool							usePicking = false;

		_bool							pickOnFloor = false;
		_bool							pickOnTerrain = false;
		_bool							pickOnGameObject = false;

		_bool							spawnColCube = false;
		_bool							spawnAABB = false;
		_bool							spawnSpawnTrigger = false;
		_bool							spawnSpawner = false;

		_bool							spawnInterMove = false;
		_bool							spawnInterMoveEndPos = false;

		_bool							spawnMonster01 = false;
		_bool							spawnMonster02 = false;
		_bool							spawnMonster03 = false;
		_bool							spawnMonster04 = false;
		_bool							spawnMonster05 = false;
		_bool							spawnMonster06 = false;
		_bool							spawnMonster07 = false;

		_bool							spawnMonster08 = false;
		_bool							spawnMonster09 = false;





	private:
		GameObject*						player = nullptr;
		Transform*						playerTransform = nullptr;
		Model*							playerModel = nullptr;

		shared_ptr<GameObject>			currentPickedObject = nullptr;
		Transform*						currentPickedObjectTransform = nullptr;
		_bool							followCameraPos = false;

		_float4							currentPickedObjectPos = { 0.f, 0.f, 0.f, 0.f };
		_float3							currentPickedObjectScale = { 1.f, 1.f, 1.f};
		_float4							currentPickedObjectMovePos = { 0.f, 0.f, 0.f, 0.f };
		_float							currentPickedObjectRot = 0.f;

	private:
		Model*							model = nullptr;
		_uint							numModelAnimations = 0;

	private:
		PICKING_TYPE					pickingType = PICKING_TYPE::PICK_NONE;

	private:
		SPAWN_TPYE						spawnType = SPAWN_TPYE::SPAWN_NONE;

	private:
		BONE							rootBone1201;
		BONE							rootBone1205;
		BONE							rootBone1003;
		BONE							rootBone1004;
		BONE							rootBone1401;
		BONE							rootBone1008;
		BONE							rootBone1503;
		BONE							rootBone1508;


		BONE							rootBoneMonster01;
		BONE							rootBoneMonster02;



		string							str1201;
		string							str1205;
		string							str1003;
		string							str1004;
		string							str1401;
		string							str1008;
		string							str1503;
		string							str1508;


		string							monster01;
		string							monster02;


		// Anim & Keyframes
		_bool							lockAnim = false;						// 모델 애니매이션 멈춤
		_bool							startKeyframe = false;					// 모델 애니매이션 멈춤
		unordered_set<string>			selectedBonesName;						// 현재 ShowBone에서 선택한 뼈 이름
		map<string, Bone*>				selectedBones;							// 선택한 뼈 이름을 통해서 실제 뼈 저장
		map<string, RUL>				selectedBonesRUL;							// bLock시 Right Up Look을 저장하기 위한 map
		map<string, _float4x4*>			selectedBonesTransfomationMatrix;			// bLock시 TransformationMatrix의 주소를 저장하기 위한 map
		map<string, _float4x4>			selectedBonesTransfomationMatrixOrigin;	// bLock시 TransformationMatrix의 값을 저장하기 위한 map
		map<string, vector<_float>>		selectedBonesRadian;						// bLock시 TransformationMatrix의 값을 수정하기 위한 Radian
		map<string, vector<KEYFRAME>>	selectedBonesKeyframes;


		ANIM_NAME_TYPE					saveAnimNameType = ANIM_END;
		ANIM_NAME_TYPE					loadAnimNameType = ANIM_END;
		string							saveAnimName = "";

		_float							keyframePosition = 0.f;
		_float							animSP = 1.f;


		_matrix							matCurTransformation;
		_int							selectBoneCount = 0;
		vector<vector<_matrix>>			tempKeyFrames;
		vector<vector<_matrix>>			playerKeyFrames;

	private:
		_float4x4*						playerBoneMatrix;
		_float4x4						playerBoneMatrixOrigin;


		// NavMesh
	private:
		_bool							pickNavMesh = false;
		vector<_vector>					cellPositions;
		vector<CellLine*>				cellLines;
		_uint							cellClickCount = 0;
		_vector							currentCellLineEndPos;

		_float							cellGlobalY = 0.f;
		_float							cellCurrentPickingY = 0.f;

		_float							floorScaleX = 10.f;
		_float							floorScaleZ = 10.f;


		_float							floorX = 0.f;
		_float							floorY = 0.f;
		_float							floorZ = 0.f;


		// SpawnTrigger
	private:
		enum ROT_TYPE			{ ROT_LEFT, ROT_BACK, ROT_RIGHT, ROT_FRONT,	ROT_NONE, };
		_int							spawnTriggerNumMonsters = 0;
		SPAWN_MONSTER_TYPE				spawnTriggerMonsterType;
		_float3							spawnTriggerMonsterPos;
		ROT_TYPE						spawnTriggerMonsterRotType;

		_int							spawnerPickingCount = 0;

		_bool							useSpawnTrigger = false;
		_bool							selectedSpawner = false;

		vector<_int>					spawnerMonsterTypes;

		// InterMove
	private:
		_float3							moveEndPos;
		ROT_TYPE						moveEndPosRotType;
		_int							moveEndPosPickingCount = 0;



	private:
		ToolStage01*					stage01 = nullptr;



		// Temp Water
	private:
		shared_ptr<TempWater>			tempWater = nullptr;

		_int							tempWaterCntZ = 0;
		_int							tempWaterCntX = 0;

		_vector							tempWaterLightDir = { 0.f, -1.f, 0.f, 0.f };
		_float							tempWaterLightX = 0.f;
		_float							tempWaterLightY = -1.f;
		_float							tempWaterLightZ = 0.f;

		_float							tempWaterLightDiffuseR = 1.f;
		_float							tempWaterLightDiffuseG = 1.f;
		_float							tempWaterLightDiffuseB = 1.f;

		_float							tempWaterLightAmbientR = 1.f;
		_float							tempWaterLightAmbientG = 1.f;
		_float							tempWaterLightAmbientB = 1.f;

		_float							tempWaterLightSpecularR = 1.f;
		_float							tempWaterLightSpecularG = 1.f;
		_float							tempWaterLightSpecularB = 1.f;

		_float							tempWaterDiffuseMaterialR = 1.f;
		_float							tempWaterDiffuseMaterialG = 1.f;
		_float							tempWaterDiffuseMaterialB = 1.f;

		_float							p = 50.f;

	public:
		static unique_ptr<LevelTool>	Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
		~LevelTool() override;
	};

}