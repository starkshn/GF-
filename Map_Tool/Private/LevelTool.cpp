#include "LevelTool.h"
#include "BoundingAABB.h"
#include "Collider.h"
#include "GameInstance.h"
#include "LevelLoading.h"
#include "TempWater.h"
#include "Transform.h"
#include "ToolTerrain.h"
#include "Layer.h"
#include "TempCube.h"
#include "TestModel.h"
#include "GameObject.h"

// stages
#include "ToolStage01.h"
#include "ToolBossStage.h"

// 바닥 충돌체
#include "ColFloor.h"
#include "ColBoundingBox.h"

// 플레이어
#include "ToolPlayer.h"

// 애니매이션
#include "Animation.h"
#include "GlobalFuncs.h"
#include "imgui.h"
#include "imgui_impl_win32.h"
#include "imgui_impl_dx11.h"
#include <d3d11.h>
#include <tchar.h>
#include <iostream>

#include <DirectXCollision.h>
#include <DirectXMath.h>
#include "DebugDraw.h"

#include <codecvt>
#include <sstream>
#include "Converter.h"

#include "SpawnTrigger.h"
#include "Spawner.h"

static _float g_fRotationY = 0.0f; // Y축 회전 각도


LevelTool::LevelTool(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: Level{ pDevice, pContext }
{
	// ReadyGaraMaskTexture();
}

HRESULT LevelTool::Initialize()
{
	// World에 필수 부품들
	{
		if (FAILED(ReadyLights()))
			return E_FAIL;

		if (FAILED(ReadyLayerMainCamera(TEXT("Layer_Camera"))))
			return E_FAIL;
	}

	// 바닥(베이스) 충돌체
	{
		if (FAILED(ReadyLayerColFloor(TEXT("Layer_ColFloor"))))
			return E_FAIL;
	}

	// 스테이지
	{
		if (FAILED(ReadyLayerStages(TEXT("Layer_Stages"))))
			return E_FAIL;
	}

	// Terrain
	{
		if (FAILED(ReadyLayerTerrain(TEXT("Layer_Terrain"))))
			return E_FAIL;
	}

	// 오브젝트
	{
		if (FAILED(ReadyLayerTestModel(TEXT("Layer_TestModel")))) return E_FAIL;
		if (FAILED(ReadyLayerToolPlayer(TEXT("Layer_Tool_Player")))) return E_FAIL;
		if (FAILED(ReadyLayerDefaultMonster01(TEXT("Layer_DefaultMonster01")))) return E_FAIL;
	}


	// 공부용
	{
		// if (FAILED(Ready_Layer_TempWater(TEXT("Layer_TempWater")))) return E_FAIL;
		// if (FAILED(Ready_Layer_Terrain(TEXT("Layer_Terrain")))) return E_FAIL;
	}

	// CellLine 디버그용
	{
		if (FAILED(ReadyLayerCellLine(TEXT("Layer_CellLine"))))
			return E_FAIL;
	}

	if (FAILED(ReadyLayerParticles(TEXT("Layer_Particle"))))
		return E_FAIL;

	auto floorObject = gameInstance->FindLastObjectInLayer(LEVEL_TOOL, LEVEL_TOOL, TEXT("Layer_ColFloor"));
    colFloor = floorObject ? dynamic_pointer_cast<ColFloor>(floorObject->shared_from_this()) : nullptr;
    if (!colFloor) return E_FAIL;
	colFloorTransform = dynamic_cast<Transform*>(colFloor->GetComponent(TEXT("Com_Transform")));
	colFloorBoundingBox = dynamic_cast<ColBoundingBox*>(colFloor->GetComponent(TEXT("Com_BoundingBox")));

	if (nullptr == colFloor || nullptr == colFloorTransform)
		return E_FAIL;

	colFloorBoundingBox->SetUsePicking(true);

	Initialize_IMGUI();

	// 콘솔 창 할당
	// AllocConsole();
	//
	// // 콘솔 출력을 위한 스트림 연결
	// FILE* stream;
	// freopen_s(&stream, "CONOUT$", "w", stdout);  // 표준 출력을 콘솔로 리디렉션
	// freopen_s(&stream, "CONOUT$", "w", stderr);  // 표준 에러 출력을 콘솔로 리디렉션


	// 몬스터들 뼈 구조 XML 파싱
	{
		Converter::GetInstance()->ExportAssetBonesToXML("../Bin/resources/Models/GF_Monsters/Monster01/Monster01.fbx", "../Bin/resources/Models/GF_Monsters/Monster01/Monster01.xml", Model::TYPE_ANIM);
		Converter::GetInstance()->ExportAssetBonesToXML("../Bin/resources/Models/GF_Monsters/Monster02/Monster02.fbx", "../Bin/resources/Models/GF_Monsters/Monster02/Monster02.xml", Model::TYPE_ANIM);
		monster01 = ReadBoneHierachyFromXML("../Bin/resources/Models/GF_Monsters/Monster01/Monster01.xml", rootBoneMonster01);
		monster02 = ReadBoneHierachyFromXML("../Bin/resources/Models/GF_Monsters/Monster02/Monster02.xml", rootBoneMonster02);
	}


	return S_OK;
}

namespace
{
	bool IsPickClick()
	{
		const auto& io = ImGui::GetIO();
		return ImGui::IsMouseReleased(ImGuiMouseButton_Right) && !io.MouseDownOwned[ImGuiMouseButton_Right]
			&& io.MouseDragMaxDistanceSqr[ImGuiMouseButton_Right] < io.MouseDragThreshold * io.MouseDragThreshold;
	}
}

void LevelTool::Update(const _float& fTimeDelta)
{
	if (usePicking && !ImGui::GetIO().WantCaptureMouse)
	{
		if (pickNavMesh)
			PickCellLines();
		else if (IsPickClick())
		{
			POINT cursor{};
			GetCursorPos(&cursor);
			ScreenToClient(g_hWnd, &cursor);
			_float4 position{};
			_float distance{};
			Picking(pickingType, spawnType, cursor.x, cursor.y, position, distance);
		}
	}

	// Get Picking Object Pos
	{
		if (nullptr != currentPickedObject && nullptr != currentPickedObjectTransform)
		{
			XMStoreFloat4(&currentPickedObjectPos, currentPickedObjectTransform->GetTransformState(Transform::STATE_POS));
		}
	}

	if (followCameraPos)
	{
		currentPickedObjectTransform->SetTransformState(Transform::STATE_POS, XMLoadFloat4(gameInstance->GetCameraPosition()));
		currentPickedObjectTransform->SetTransformState(Transform::STATE_LOOK, XMLoadFloat4(gameInstance->GetCameraState(Engine::CAMERA_STATE::LOOK)));
		currentPickedObjectTransform->SetTransformState(Transform::STATE_UP, XMLoadFloat4(gameInstance->GetCameraState(Engine::CAMERA_STATE::UP)));
		currentPickedObjectTransform->SetTransformState(Transform::STATE_RIGHT, XMLoadFloat4(gameInstance->GetCameraState(Engine::CAMERA_STATE::RIGHT)));
	}


	for (_int i = 0; i < cellLines.size(); ++i)
	{
		cellLines[i]->Update(XMMatrixIdentity());
		gameInstance->AddRenderObject(Renderer::RG_PRIORITY, cellLines[i]);
	}
}


HRESULT LevelTool::Render()
{
#ifdef _DEBUG
	SetWindowText(g_hWnd, TEXT("Tool 레벨 입니다."));
#endif

	Render_IMGUI();

	RenderCellLine();

	return S_OK;
}

HRESULT LevelTool::ReadyLayerTempWater(const _wstring& strLayerTag)
{
	if (FAILED(gameInstance->AddGameObjectToLayer(_uint(LEVEL_TOOL), TEXT("Prototype_GameObject_TempWater"), _uint(LEVEL_TOOL), strLayerTag, nullptr)))
		return E_FAIL;

	obj = gameInstance->FindLastObjectInLayer(LEVEL_TOOL, LEVEL_TOOL, TEXT("Layer_TempWater"));

	if (obj != nullptr)
	{
		tempWater = obj ? dynamic_pointer_cast<TempWater>(obj->shared_from_this()) : nullptr;
	}

	return S_OK;
}

string LevelTool::ReadBoneHierachyFromXML(const _char* pFilePath, BONE& pRootBone)
{
	// 상대 경로를 절대 경로로 변환
	std::filesystem::path relativePath(pFilePath);
	std::filesystem::path absolutePath = std::filesystem::absolute(relativePath);

	std::filesystem::path pFilePathNow = pFilePath;

	// 1. 파일 이름만 추출: "1201_Right_Bones.xml"
	std::string fileName = pFilePathNow.filename().string();

	// 2. 확장자 제거: "1201_Right_Bones"
	std::string stem = pFilePathNow.stem().string();

	std::string result;
	// 3. 언더바 위치 찾기
	size_t pos = stem.find('_');
	if (pos != std::string::npos)
	{
		// 언더바 앞부분만 추출: "1201_Right"
		result = stem.substr(0, pos);
	}


	tinyxml2::XMLDocument pDoc;
	if (pDoc.LoadFile(absolutePath.string().c_str()) != tinyxml2::XML_SUCCESS)
		return "";

	string rootBoneName = "Bone" + result;

	tinyxml2::XMLElement* pRoot = pDoc.FirstChildElement("Bones");
	if (!pRoot)
		return "";

	tinyxml2::XMLElement* pRootBoneEle = pRoot->FirstChildElement("Bone");
	if (!pRootBoneEle)
		return "";

	ParseBoneElement(pRootBoneEle, pRootBone);

	return rootBoneName;
}

void LevelTool::ParseBoneElement(tinyxml2::XMLElement* pElement, BONE& parentBone)
{
	const _char* pBoneName = pElement->Attribute("Name");
	if (pBoneName)
	{
		parentBone.strName = pBoneName;
	}

	tinyxml2::XMLElement* pChildElement = pElement->FirstChildElement("Bone");
	while (pChildElement)
	{
		BONE ChildBone;

		ParseBoneElement(pChildElement, ChildBone);

		parentBone.Child.push_back(ChildBone);

		pChildElement = pChildElement->NextSiblingElement("Bone");
	}
}

HRESULT LevelTool::ReadyLights()
{
	LIGHT_DESC light{};
	light.eType = LIGHT_DESC::TYPE_DIRECTIONAL;
	light.vDirection = _float4(0.6f, -1.f, -0.4f, 0.f);
	light.vDiffuse = _float4(0.76f, 0.78f, 0.82f, 1.f);
	light.vAmbient = _float4(0.25f, 0.25f, 0.25f, 1.f);
	light.vSpecular = _float4(0.04f, 0.04f, 0.04f, 0.f);
	return gameInstance->AddLight(light);
}

HRESULT LevelTool::Ready_Layer_Test_Camera(const _wstring& strLayerTag)
{
	if (FAILED(gameInstance->AddGameObjectToLayer(_uint(LEVEL_TOOL), TEXT("Prototype_GameObject_Camera"), _uint(LEVEL_TOOL), strLayerTag, nullptr)))
		return E_FAIL;
	return S_OK;
}


HRESULT LevelTool::ReadyLayerMainCamera(const _wstring& strLayerTag)
{
	ToolMainCamera::TOOL_MAIN_CAM_DESC Desc{};

	Desc.fSpeedPerSec = 8.f;
	Desc.fRotSpeedPerSec = XMConvertToRadians(180.f);
	Desc.fMouseSensor = 0.0008f;
	Desc.fFovY = XMConvertToRadians(60.f);
	Desc.fAspectRatio = static_cast<_float>(g_iWinSizeX) / g_iWinSizeY;
	Desc.fNear = 0.1f;
	Desc.fFar = 1000.f;
	Desc.vEye = _float3(7.26f, 14.36f, -9.45f);
	Desc.vAt = _float3(0.f, 0.f, 0.f);


	if (FAILED(gameInstance->AddGameObjectToLayer(_uint(LEVEL_TOOL), TEXT("Prototype_GameObject_Camera"), _uint(LEVEL_TOOL), strLayerTag, &Desc)))
		return E_FAIL;
	return S_OK;
}

HRESULT LevelTool::ReadyLayerTerrain(const _wstring& strLayerTag)
{
	// if (FAILED(m_pGameInstance->AddGameObjectToLayer(_uint(LEVEL_TOOL), TEXT("Prototype_GameObject_Terrain"), _uint(LEVEL_TOOL), strLayerTag, nullptr)))
	// 	return E_FAIL;
	//
	// m_pObj = m_pGameInstance->FindLastObjectInLayer(LEVEL_TOOL, TEXT("Prototype_GameObject_Terrain"), LEVEL_TOOL, TEXT("Layer_Terrain"));
	//
	// if (m_pObj != nullptr)
	// {
	// 	m_pTerrain = dynamic_cast<CTool_Terrain*>(m_pObj);
	// }

	return S_OK;
}

HRESULT LevelTool::ReadyLayerColFloor(const _wstring& strLayerTag)
{
	if (FAILED(gameInstance->AddGameObjectToLayer(_uint(LEVEL_TOOL), TEXT("Prototype_GameObject_ColFloor"), _uint(LEVEL_TOOL), strLayerTag, nullptr)))
		return E_FAIL;

	return S_OK;
}

HRESULT LevelTool::ReadyLayerTestModel(const _wstring& strLayerTag)
{
	// for (size_t i = 0; i < 20; i++)
	// 	if (FAILED(m_pGameInstance->AddGameObjectToLayer(_uint(LEVEL_TOOL), TEXT("Prototype_GameObject_TestModel"), _uint(LEVEL_TOOL), strLayerTag, nullptr))) return E_FAIL;

	return S_OK;
}

HRESULT LevelTool::ReadyLayerDefaultMonster01(const _wstring& strLayerTag)
{
	//CGameObject::GAMEOBJECT_DESC pDesc;
	//pDesc.strObjectTag = "MONSTER";
	//pDesc.vSpawnPos = _float3{ 0.f, 0.f, -1.f };

	//if (FAILED(m_pGameInstance->AddGameObjectToLayer(_uint(LEVEL_TOOL), TEXT("Prototype_GameObject_Monster01"), _uint(LEVEL_TOOL), strLayerTag, (void*)&pDesc))) return E_FAIL;

	//if (FAILED(m_pGameInstance->AddGameObjectToLayer(_uint(LEVEL_TOOL), TEXT("Prototype_GameObject_Boss"), _uint(LEVEL_TOOL), strLayerTag, nullptr))) return E_FAIL;

	return S_OK;
}

HRESULT LevelTool::ReadyLayerStages(const _wstring& strLayerTag)
{
	// 스테이지 LEVEL_TOOL에 추가
	{
		if (FAILED(gameInstance->AddGameObjectToLayer(_uint(LEVEL_TOOL), TEXT("Prototype_GameObject_Stage01"), _uint(LEVEL_TOOL), strLayerTag, nullptr)))
			return E_FAIL;

		ToolStage01* pStage01 = static_cast<ToolStage01*>(gameInstance->FindLastObjectInLayer(LEVEL_TOOL, LEVEL_TOOL, strLayerTag));
		if (nullptr != pStage01)
		{
			stage01 = pStage01;
		}
	}

	// 보스 스테이지 LEVEL_TOOL에 추가
	{
		 // if (FAILED(m_pGameInstance->AddGameObjectToLayer(_uint(LEVEL_TOOL), TEXT("Prototype_GameObject_Boss_Stage"), _uint(LEVEL_TOOL), strLayerTag, nullptr))) return E_FAIL;
	}


	return S_OK;
}

HRESULT LevelTool::ReadyLayerToolPlayer(const _wstring& strLayerTag)
{
	GameObject::GAMEOBJECT_DESC pDesc;
	pDesc.strObjectTag = "PLAYER";
	pDesc.vSpawnPos = _float3{0.f, 0.f, 0.f};

	if (FAILED(gameInstance->AddGameObjectToLayer(_uint(LEVEL_TOOL), TEXT("Prototype_GameObject_Tool_Player"), _uint(LEVEL_TOOL), strLayerTag, (void*)&pDesc))) return E_FAIL;

	return S_OK;
}

HRESULT LevelTool::ReadyLayerCellLine(const _wstring& strLayerTag)
{


	return S_OK;
}

HRESULT LevelTool::ReadyLayerParticles(const _wstring& strLayerTag)
{
	if (FAILED(gameInstance->AddGameObjectToLayer(LEVEL_TOOL, TEXT("Prototype_GameObject_Particle_Snow"), LEVEL_TOOL, strLayerTag)))
		return E_FAIL;

	return S_OK;
}

void LevelTool::ResetVtxCnt(_int iCntX, _int iCntZ)
{

	if (nullptr == tempWater)
	{
		obj = gameInstance->FindLastObjectInLayer(LEVEL_TOOL, LEVEL_TOOL, TEXT("Layer_TempWater"));

		if (obj != nullptr)
		{
			tempWater = obj ? dynamic_pointer_cast<TempWater>(obj->shared_from_this()) : nullptr;
			tempWater->Reset_Vtx_Cnt(tempWaterCntZ, tempWaterCntX);
		}
	}
	else
	{
		tempWater->Reset_Vtx_Cnt(tempWaterCntZ, tempWaterCntX);
	}
}

void LevelTool::Initialize_IMGUI()
{
	// ImGui 컨텍스트 생성
	IMGUI_CHECKVERSION();
	ImGui::CreateContext();

	ImGuiIO& IO = ImGui::GetIO();
	(void)IO; // 사용하지 않는 변수 경고 방지

	// ImGui 설정
	IO.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;			// 키보드 내비게이션 활성화
	IO.ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;			// 게임패드 내비게이션 활성화
	IO.ConfigFlags |= ImGuiConfigFlags_DockingEnable;				 // 도킹 기능 활성화
	IO.ConfigFlags |= ImGuiConfigFlags_ViewportsEnable;				 // 멀티 뷰포트 활성화

	// ImGui 스타일 설정 (옵션)
	ImGui::StyleColorsDark(); // 기본 어두운 테마
	// ImGui::StyleColorsClassic(); // 클래식 테마
	// ImGui::StyleColorsLight(); // 밝은 테마

	// ImGui Win32 백엔드 초기화
	ImGui_ImplWin32_Init(g_hWnd);

	// ImGui DirectX 11 백엔드 초기화
	ImGui_ImplDX11_Init(device.Get(), deviceContext.Get());
}

void LevelTool::Render_IMGUI()
{
	// ImGui 프레임 시작
	ImGui_ImplDX11_NewFrame();
	ImGui_ImplWin32_NewFrame();
	ImGui::NewFrame();


	if (nullptr != player)
	{
		if (rootBone1201.Child.empty() && rootBone1205.Child.empty() && rootBone1003.Child.empty() && rootBone1004.Child.empty() && rootBone1401.Child.empty())
		{
			str1201 = ReadBoneHierachyFromXML("../Bin/resources/Models/GF_Player/1201_Right/1201_Right_Bones.xml", rootBone1201);
			str1205 = ReadBoneHierachyFromXML("../Bin/resources/Models/GF_Player/1205_Right/1205_Right_Bones.xml", rootBone1205);
			str1004 = ReadBoneHierachyFromXML("../Bin/resources/Models/GF_Player/1004_Right/1004_Right_Bones.xml", rootBone1004);
			str1003 = ReadBoneHierachyFromXML("../Bin/resources/Models/GF_Player/1003_Right/1003_Right_Bones.xml", rootBone1003);
			str1401 = ReadBoneHierachyFromXML("../Bin/resources/Models/GF_Player/1401_Right/1401_Right_Bones.xml", rootBone1401);
			str1008 = ReadBoneHierachyFromXML("../Bin/resources/Models/GF_Player/1008_Right/1008_Right_Bones.xml", rootBone1008);
			str1503 = ReadBoneHierachyFromXML("../Bin/resources/Models/GF_Player/1503_Right/1503_Right_Bones.xml", rootBone1503);
			str1508 = ReadBoneHierachyFromXML("../Bin/resources/Models/GF_Player/1508_Right/1508_Right_Bones.xml", rootBone1508);





		}
	}

	const auto* viewport = ImGui::GetMainViewport();
	ImGui::SetNextWindowPos(ImVec2(viewport->WorkPos.x + 16, viewport->WorkPos.y + 16), ImGuiCond_FirstUseEver);
	ImGui::SetNextWindowSize(ImVec2(440, 620), ImGuiCond_FirstUseEver);
	ImGui::SetNextWindowSizeConstraints(ImVec2(390, 240), viewport->WorkSize);
	ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(14, 12));
	ImGui::PushStyleVar(ImGuiStyleVar_FramePadding, ImVec2(7, 5));
	ImGui::PushStyleVar(ImGuiStyleVar_ItemSpacing, ImVec2(8, 7));
	ImGui::PushStyleVar(ImGuiStyleVar_FrameRounding, 3.f);
	if (ImGui::Begin("Map Tool", nullptr, ImGuiWindowFlags_NoDocking))
	{
		Render_Camera_Pos();
		ImGui::Spacing();
		if (ImGui::BeginTabBar("Tools"))
		{
			auto tab = [](const char* label, auto draw)
			{
				if (!ImGui::BeginTabItem(label))
					return;
				if (ImGui::BeginChild(label, ImVec2(0, 0), false, ImGuiWindowFlags_HorizontalScrollbar))
					draw();
				ImGui::EndChild();
				ImGui::EndTabItem();
			};
			tab("Scene", [&] { Render_Picking_Info(); });
			tab("Events", [&] { RenderSpawnTriggerInfo(); RenderInterMoveInfo(); });
			tab("Animation", [&] { RenderPlayerAnimInfo(); RenderPickedObjectAnimInfo(); RenderAnimTool(); });
			tab("Bones", [&] {
				if (player)
					ShowBoneHierarchy();
				RenderMonsterBonesFromXML();
			});
			tab("Water", [&] { Render_TempWater(); });
			ImGui::EndTabBar();
		}
	}
	ImGui::End();
	ImGui::PopStyleVar(4);


	// ImGui 프레임 완료
	ImGui::Render();


	// ImGui 그리기
	ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());
	ImGui::UpdatePlatformWindows();
	ImGui::RenderPlatformWindowsDefault();
}

void LevelTool::Render_Camera_Pos()
{
	obj = gameInstance->FindLastObjectInLayer(LEVEL_TOOL, LEVEL_TOOL, TEXT("Layer_Camera"));
	if (obj)
	{
		cam = static_cast<ToolMainCamera*>(obj);

		if (cam)
		{
			ImGui::PushID("Camera");
			ImGui::SeparatorText("Camera");
			_vector vPos = cam->Get_Pos();
			_float3 eye;
			XMStoreFloat3(&eye, vPos);
			ImGui::Text("X  %.2f     Y  %.2f     Z  %.2f", eye.x, eye.y, eye.z);
			ImGui::TextDisabled("WASD  Move    Q/E  Down/Up    Tab  Lock");
			ImGui::TextDisabled("RMB drag  Look    Wheel  Zoom    RMB click  Pick");

			ImGui::PopID();
		}
	}
}

void LevelTool::Render_TempWater()
{
	// ImGui UI 생성 (예시)
	{
		ImGui::PushID("Temp Water");
		ImGui::SeparatorText("Temp Water");
		ImGui::Text("Input Cnt X, Y");

		ImGui::InputInt("Input Cnt Z ", &tempWaterCntZ);
		ImGui::InputInt("Input Cnt X ", &tempWaterCntX);

		if (ImGui::Button("Adjust"))
			ResetVtxCnt(tempWaterCntZ, tempWaterCntX); // 버튼이 클릭되면 MyFunction 호출


		ImGui::Text("Input TW Light Dir");
		ImGui::InputFloat("DIR X", &tempWaterLightX);
		ImGui::InputFloat("DIR Y", &tempWaterLightY);
		ImGui::InputFloat("DIR Z", &tempWaterLightZ);

		if (ImGui::Button("Adjust TW Light Dir"))
		{
			tempWaterLightDir = { tempWaterLightX, tempWaterLightY, tempWaterLightZ };
			if (tempWater)
				tempWater->Set_Light_Direction(tempWaterLightDir);
		}


		ImGui::Text("Diffuse Light");
		ImGui::InputFloat("Diffuse R", &tempWaterLightDiffuseR);
		ImGui::InputFloat("Diffuse G", &tempWaterLightDiffuseG);
		ImGui::InputFloat("Diffuse B", &tempWaterLightDiffuseB);

		if (ImGui::Button("Adjust Diffuse Light"))
		{
			if (tempWater)
				tempWater->Set_Light_Diffuse({ tempWaterLightDiffuseR, tempWaterLightDiffuseG, tempWaterLightDiffuseB });
		}

		ImGui::Text("Ambient Light");
		ImGui::InputFloat("Ambient R", &tempWaterLightAmbientR);
		ImGui::InputFloat("Ambient G", &tempWaterLightAmbientG);
		ImGui::InputFloat("Ambient B", &tempWaterLightAmbientB);

		if (ImGui::Button("Adjust Ambient"))
		{
			if (tempWater)
				tempWater->Set_Light_Ambient({ tempWaterLightAmbientR, tempWaterLightAmbientG, tempWaterLightAmbientB });
		}

		ImGui::Text("Specular Light");
		ImGui::InputFloat("Specular R", &tempWaterLightSpecularR);
		ImGui::InputFloat("Specular G", &tempWaterLightSpecularG);
		ImGui::InputFloat("Specular B", &tempWaterLightSpecularB);

		if (ImGui::Button("Adjust Specular"))
		{
			if (tempWater)
				tempWater->Set_Light_Specular({ tempWaterLightAmbientR, tempWaterLightAmbientG, tempWaterLightAmbientB });
		}


		ImGui::Text("Specular P");
		ImGui::InputFloat("POW : ", &p);

		if (ImGui::Button("Adjust P"))
		{
			if (tempWater != nullptr)
			{
				tempWater->Set_Light_Specular_P(p);
			}
		}

		ImGui::PopID();
	}

}

void LevelTool::Render_Picking_Info()
{
	ImGui::PushID("Picking Info");
	ImGui::SeparatorText("Picking Info");

	// 피킹 여부
	if (ImGui::CollapsingHeader("Picking"))
	{
		if (ImGui::BeginTable("split", 2))
		{
			ImGui::TableNextColumn(); ImGui::Checkbox("No Picking", &notPicking);
			ImGui::TableNextColumn(); ImGui::Checkbox("Use Picking", &usePicking);
			ImGui::EndTable(); // 테이블 종료
		}
	}

	// 어디에 피킹하여 스폰 할 것인지
	if (ImGui::CollapsingHeader("Pick on Where"))
	{
		if (ImGui::BeginTable("split", 3))
		{
			ImGui::TableNextColumn(); ImGui::Checkbox("Floor", &pickOnFloor);
			ImGui::TableNextColumn(); ImGui::Checkbox("Terrain", &pickOnTerrain);
			ImGui::TableNextColumn(); ImGui::Checkbox("GameObject", &pickOnGameObject);
			ImGui::EndTable(); // 테이블 종료
		}
	}

	// 스폰을 한다면 무슨 오브젝트를 스폰 할 것인지
	if (ImGui::CollapsingHeader("Spawn Type Or NavMesh"))
	{
		if (ImGui::BeginTable("split", 3))
		{
			ImGui::TableNextColumn(); ImGui::Checkbox("Nav Mesh", &pickNavMesh);
			ImGui::TableNextColumn(); ImGui::Checkbox("Col Cube", &spawnColCube);
			ImGui::TableNextColumn(); ImGui::Checkbox("AABB", &spawnAABB);
			ImGui::TableNextColumn(); ImGui::Checkbox("SpawnTrigger", &spawnSpawnTrigger);
			ImGui::TableNextColumn(); ImGui::Checkbox("Spawner", &spawnSpawner);
			ImGui::TableNextColumn(); ImGui::Checkbox("InterMove", &spawnInterMove);
			ImGui::TableNextColumn(); ImGui::Checkbox("InterMoveEndPos", &spawnInterMoveEndPos);


			ImGui::TableNextColumn(); ImGui::Checkbox("Monster01", &spawnMonster01);
			ImGui::TableNextColumn(); ImGui::Checkbox("Monster02", &spawnMonster02);
			ImGui::TableNextColumn(); ImGui::Checkbox("Monster03", &spawnMonster03);
			ImGui::TableNextColumn(); ImGui::Checkbox("Monster04", &spawnMonster04);
			ImGui::TableNextColumn(); ImGui::Checkbox("Monster05", &spawnMonster05);
			ImGui::TableNextColumn(); ImGui::Checkbox("Monster06", &spawnMonster06);
			ImGui::TableNextColumn(); ImGui::Checkbox("Monster07", &spawnMonster07);

			// 새로 추가 된거
			ImGui::TableNextColumn(); ImGui::Checkbox("Monster08", &spawnMonster08);
			ImGui::TableNextColumn(); ImGui::Checkbox("Monster09", &spawnMonster09);

			ImGui::EndTable(); // 테이블 종료
		}
	}

	if (ImGui::Button("Reset Picking Info"))
	{
		Reset_Picking_Info();
	}

	// 스폰을 한다면 무슨 오브젝트를 스폰 할 것인지
	if (ImGui::CollapsingHeader("Nav Mesh"))
	{

		if (pickNavMesh)
		{
			if (ImGui::Button("Export Current NavMesh"))
			{
				ExportNavMesh();
			}
		}

		if (ImGui::Button("Reset Cell Line"))
		{
			ResetCellLine();
		}

		ImGui::Text("Floor Scale X : %.2f", &floorScaleX);
		ImGui::InputFloat("Floor Scale X Input", &floorScaleX);
		ImGui::SliderFloat("Floor Scale X Slider", &floorScaleX, 1.f, 200.f);

		ImGui::Text("Floor Scale Z : %.2f", &floorScaleZ);
		ImGui::InputFloat("Floor Scale Z Input", &floorScaleZ);
		ImGui::SliderFloat("Floor Scale Z Slider", &floorScaleZ, 1.f, 200.f);


		ImGui::Text("Floor POS X : %.2f", &floorX);
		ImGui::InputFloat("Floor POS X Input", &floorX);
		ImGui::SliderFloat("Floor POS X Slider", &floorX, -150.f, 150.f);

		ImGui::Text("Floor POS Y : %.2f", &floorY);
		ImGui::InputFloat("Floor POS Y Input", &floorY);
		ImGui::SliderFloat("Floor POS Y Slider", &floorY, -5.f, 10.f);

		ImGui::Text("Floor POS Z : %.2f", &floorZ);
		ImGui::InputFloat("Floor POS Z Input", &floorZ);
		ImGui::SliderFloat("Floor POS Z Slider", &floorZ, -150.f, 150.f);


		colFloorTransform->Scaling(floorScaleX, 0.5f, floorScaleZ);

		_vector vPos = colFloorTransform->GetTransformState(Transform::STATE_POS);
		vPos.m128_f32[0] = floorX;
		vPos.m128_f32[1] = floorY;
		vPos.m128_f32[2] = floorZ;
		colFloorTransform->SetTransformState(Transform::STATE_POS, vPos);

	}


	if (ImGui::CollapsingHeader("AABB"))
	{
		if (ImGui::Button("Save AABB Info"))
		{
			SaveAABBInfo();
		}
	}


	if (nullptr != player)
	{
		if (ImGui::Button("Attach Player To Camera"))
		{
			AttachPlayerToCamera();
		}

		ImGui::SameLine();

		if (ImGui::Button("Detach Player From Camera"))
		{
			DetachPlayerFromCamera();
		}
	}


	if (nullptr != currentPickedObject && nullptr != currentPickedObjectTransform)
	{
		ImGui::PushID("Picking Object Info");
		ImGui::SeparatorText("Picking Object Info");

		ImGui::Text("Cur Pos : %.2f, %.2f, %.2f", currentPickedObjectPos.x, currentPickedObjectPos.y, currentPickedObjectPos.z);

		if (ImGui::SliderFloat3("Moving XYZ", &currentPickedObjectPos.x, -300.0f, 300.0f) || ImGui::InputFloat3("Moving XYZ (Input)", &currentPickedObjectPos.x, "%.2f"))
		{
			currentPickedObjectMovePos.w = 0.f;

			_vector vOriginPos = XMLoadFloat4(&currentPickedObjectPos);
			currentPickedObjectTransform->SetTransformState(Transform::STATE_POS, vOriginPos);
		}


		_vector vUp = currentPickedObjectTransform->GetTransformState(Transform::STATE_UP);
		currentPickedObjectTransform->Rotation(vUp, currentPickedObjectRot);


		// Scaling 슬라이더 및 입력 필드
		if (ImGui::SliderFloat3("Scaling XYZ (Slider)", &currentPickedObjectScale.x, 1.f, 100.f) || ImGui::InputFloat3("Scaling XYZ (Input)", &currentPickedObjectScale.x, "%.2f"))
		{
			currentPickedObjectTransform->Scaling(currentPickedObjectScale.x, currentPickedObjectScale.y, currentPickedObjectScale.z);
		}



		// Y축 회전 슬라이더 및 입력 필드
		if (ImGui::SliderFloat("Rotation Y (Slider)", &g_fRotationY, -XM_PI, XM_PI, "%.2f rad") ||
			ImGui::InputFloat("Rotation Y (Input)", &g_fRotationY, 0.01f, 0.1f, "%.2f rad"))
		{
			_vector vAxisY = XMVectorSet(0.f, 1.f, 0.f, 0.f); // Y축 벡터
			currentPickedObjectTransform->Rotation(vAxisY, g_fRotationY);
		}

		if (ImGui::Button("Reset Rot Y"))
		{
			g_fRotationY = 0.f;
		}


		// ImGui::SliderFloat3("Scaling XYZ", &m_vCurrent_Picked_Object_Scale.x, 1.f, 100.f);
		// m_pCurrent_Picked_Object_Transform->Scaling(m_vCurrent_Picked_Object_Scale.x, m_vCurrent_Picked_Object_Scale.y, m_vCurrent_Picked_Object_Scale.z);


		ImGui::SliderFloat("Angle", &currentPickedObjectRot, 0.0f, XM_PI, "%.5f deg");
		ImGui::Text("Current Angle: %.5f degrees", currentPickedObjectRot);

		ImGui::PopID();
	}


	if (nullptr != currentPickedObject)
	{
		if (ImGui::Button("Remove"))
		{
			if (gameInstance->RemoveObject(LEVEL_TOOL, currentPickedObject.get()))
			{
				ResetRef(currentPickedObject);
				currentPickedObjectTransform = nullptr;

				currentPickedObject = nullptr;
				currentPickedObjectTransform = nullptr;
			}
		}
	}


	if (selectedSpawner)
	{
		// Enum을 string으로 변환
		static const _char* pMonsterTypes[] = { "Monster01 Sword Default", "Monster02 Red ", "Monster03 : Arrow", "Monster04 : Yellow ", "Monster05 : horse ", "Monster06 : Chang Default "};

		// 회전 타입 선택

		SPAWN_MONSTER_TYPE eCurSpawnMonsterType = SPAWN_MONSTER_TYPE::MONSTER01;

		static _int iMonsterType = static_cast<_int>(eCurSpawnMonsterType);
		if (ImGui::Combo("Rotation Type", &iMonsterType, pMonsterTypes, IM_ARRAYSIZE(pMonsterTypes)))
		{
			eCurSpawnMonsterType = static_cast<SPAWN_MONSTER_TYPE>(iMonsterType);

			if (nullptr != currentPickedObject)
			{
				if (false == strcmp("Spawner", currentPickedObject->GetObjectTag().c_str()))
				{
					static_cast<Spawner*>(currentPickedObject.get())->SetSpawnMonsterType(eCurSpawnMonsterType);
				}
			}


			_int a = 10;
		}

		if (ImGui::Button("Save Spawner Spawn Monster Type"))
		{

			selectedSpawner = false;
		}
	}




	ImGui::PopID();

}

void LevelTool::Reset_Picking_Info()
{
	notPicking = true;
	usePicking = false;

	pickOnFloor = false;
	pickOnTerrain = false;
	pickOnGameObject = false;

	spawnMonster01 = false;

	spawnColCube = false;
	spawnAABB = false;
	spawnSpawnTrigger = false;
	spawnSpawner = false;
	spawnInterMove = false;
	spawnInterMoveEndPos = false;
}

void LevelTool::RenderPlayerAnimInfo()
{
	ImGui::PushID("Player Anim Info");
	ImGui::SeparatorText("Player Anim Info");

	if (nullptr != player)
	{
		if (ImGui::CollapsingHeader("Player Model Toggle"))
		{
			ToolPlayer* pPlayer = static_cast<ToolPlayer*>(player);

			if (ImGui::Button("Next Model"))
			{
				playerModel->ResetCurAnimation();
				pPlayer->Increase_ModelNum();
				playerModel = static_cast<Model*>(pPlayer->Get_CurrentModel());
			}

			ImGui::SameLine();

			if (ImGui::Button("Prev Model"))
			{
				pPlayer->Decrease_ModelNum();
				playerModel->ResetCurAnimation();
				playerModel = static_cast<Model*>(pPlayer->Get_CurrentModel());
			}
		}

		if (ImGui::CollapsingHeader("Player Anim Toggle"))
		{
			ImGui::Text("NumAnimations: %d ", numModelAnimations);
			ImGui::Text("Current Animation Index: %d ", playerModel->GetCurAnimationIndex());

			if (ImGui::Button("Play Current Anim"))
			{
				// 현재 애니매이션 재생 중이라면 replay when playing
				if (playerModel->IsAnimationPlaying())
				{
					playerModel->SetAnimationPlayType(Animation::PLAY_TYPE::REPLAY_WHEN_PLAY);
				}
				// 현재 애니매이션 재생중이 아니라면 그대로 ONCE 재생
				else
				{
					playerModel->ResetCurAnimation();
					playerModel->SetAnimationPlayType(Animation::PLAY_TYPE::ONCE);
				}
			}

			if (ImGui::Button("Play Next Animation"))
			{
				// m_pPlayerModel->ResetCurrentAnimation();
				_int iFrom = playerModel->GetCurAnimationIndex();
				_int iTo = playerModel->GetNextValidAnimationIndex();
				playerModel->SetInterpolationAnimationIndex(iFrom, iTo);

				// m_pPlayerModel->SetCurrentAnimationIndex(m_pPlayerModel->GetNextValidAnimationIndex());

			}
			ImGui::SameLine();

			if (ImGui::Button("Play Prev Animation"))
			{
				// m_pPlayerModel->ResetCurrentAnimation();
				_int iFrom = playerModel->GetCurAnimationIndex();
				_int iTo = playerModel->GetPrevValidAnimationIndex();
				playerModel->SetInterpolationAnimationIndex(iFrom, iTo);

				// m_pPlayerModel->ResetCurrentAnimation();
				// m_pPlayerModel->SetCurrentAnimationIndex(m_pPlayerModel->GetPrevValidAnimationIndex());
			}
		}

		const vector<unique_ptr<Bone>>& vecBones = playerModel->GetBoneVector();
	}

	ImGui::PopID();
}

void LevelTool::ShowBoneHierarchy()
{

	ImGui::PushID("Bone Hierarchy");
	ImGui::SeparatorText("Bone Hierarchy");

	RenderBones(rootBone1201, str1201);
	RenderBones(rootBone1205, str1205);
	RenderBones(rootBone1003, str1003);
	RenderBones(rootBone1004, str1004);
	RenderBones(rootBone1401, str1401);
	RenderBones(rootBone1008, str1008);
	RenderBones(rootBone1503, str1503);
	RenderBones(rootBone1508, str1508);

	ImGui::PopID();

}

void LevelTool::RenderBones(const BONE& bone, string strRootBoneName)
{
	string RootBoneName = bone.strName + strRootBoneName;

	// 현재 뼈대가 선택되었는지 확인
	_bool isSelected = selectedBonesName.find(bone.strName) != selectedBonesName.end();

	if (ImGui::TreeNode(RootBoneName.c_str()))
	{
		// 체크박스를 트리 노드와 같은 줄에 렌더링
		ImGui::SameLine();
		if (ImGui::Checkbox(("##" + RootBoneName).c_str(), &isSelected))
		{
			if (isSelected)
			{
				selectedBonesName.insert(bone.strName);  // 선택된 뼈대 추가
				Bone* pBone = playerModel->GetBone(bone.strName.c_str());
				selectedBones.insert({bone.strName, pBone });
			}
			else
			{
				auto iter = find_if(selectedBones.begin(), selectedBones.end(), [&bone](const std::pair<const string, Engine::Bone*>& pair)
					{
						if (false == strcmp(bone.strName.c_str(), pair.first.c_str()))
							return true;
						return false;
					}
				);

				if (selectedBones.end() != iter)
					selectedBones.erase((*iter).first);

				selectedBonesName.erase(bone.strName);   // 선택된 뼈대 제거
			}
		}

		for (const auto& childBone : bone.Child)
		{
			RenderBones(childBone, "");
		}

		ImGui::TreePop();
	}
}

void LevelTool::RenderAnimTool()
{
	ImGui::PushID("Anim Tool");
	ImGui::SeparatorText("Anim Tool");

	if (0 != selectedBonesName.size())
	{
		string strModelName = playerModel->GetModelName();
		ImGui::Text("Current Model Name : %s", strModelName.c_str());

		ImGui::Text("Select Bone Count : %d", selectedBonesName.size());

		for (string Name : selectedBonesName)
		{
			ImGui::Text("Select Bone Name : %s", Name.c_str());
		}

		// 현재 모델의 애니매이션 재생을 막는다. TransfmationMatrix를 수정할 준비를 해준다.
		string strLockBTNName = "Lock Current Mode : " + strModelName;
		if (ImGui::Button(strLockBTNName.c_str()))
		{
			if (!lockAnim)
			{
				lockAnim = true;
				playerModel->SetLockAnim();

				// 선택된 뼈 만큼 루프를 돈다. -> 각 뼈에 대한 초기 TransformationMatrix의 주소 TransformationMatrix값, Right, Up, Look 값을 저장한다.
				for (auto& Pair : selectedBones)
				{
					if (nullptr != Pair.second)
					{
						// TransformationMatrix의 주소를 담아둔다.
						_float4x4* pBoneLockTransformMatrix = Pair.second->GetTransformationMatrix();
						selectedBonesTransfomationMatrix.insert({ Pair.first, pBoneLockTransformMatrix });

						// 회전 시킬 기준이 되는 Right, Up, Look을 담아둔다.
						{
							_float3 vRIGHT, vUP, vLOOK, vPOS;

							memcpy(&vRIGHT, &pBoneLockTransformMatrix->m[0], sizeof(_float3));
							memcpy(&vUP, &pBoneLockTransformMatrix->m[1], sizeof(_float3));
							memcpy(&vLOOK, &pBoneLockTransformMatrix->m[2], sizeof(_float3));
							memcpy(&vPOS, &pBoneLockTransformMatrix->m[3], sizeof(_float3));

							XMStoreFloat3(&vRIGHT, XMVector3Normalize(XMLoadFloat3(&vRIGHT)));
							XMStoreFloat3(&vUP, XMVector3Normalize(XMLoadFloat3(&vUP)));
							XMStoreFloat3(&vLOOK, XMVector3Normalize(XMLoadFloat3(&vLOOK)));

							RUL rul{};
							rul.vRight = vRIGHT;
							rul.vUp = vUP;
							rul.vLook = vLOOK;
							rul.vPos = vPOS;
							selectedBonesRUL.insert({ Pair.first, rul });

							// TransformationMatrixOrigin을 담아둔다.
							selectedBonesTransfomationMatrixOrigin.insert({ Pair.first, *Pair.second->GetTransformationMatrix() });
						}

						vector<_float> vRotXYZ = { 0.f, 0.f, 0.f };
						vector<_float> vPosXYZ = { 0.f, 0.f, 0.f };
						selectedBonesRadian.insert({ Pair.first, vRotXYZ });
					}
				}
			}
		}

		// 현재 모델의 애니매이션 재생을 다시 할 수 있도록 Lock을 푼다. TransfmationMatrix를 수정하지 않겠다.
		string strReleaseLockBTNName = "Release Lock Current Model : " + strModelName;
		if (ImGui::Button(strReleaseLockBTNName.c_str()))
		{
			if (lockAnim)
			{
				lockAnim = false;
				playerModel->ReleaseLockAnim();

				selectedBonesName.clear();
				selectedBones.clear();
				selectedBonesRUL.clear();
				selectedBonesTransfomationMatrix.clear();
				selectedBonesTransfomationMatrixOrigin.clear();
				selectedBonesRadian.clear();

				startKeyframe = false;
			}
		}

		startKeyframe;

		if (lockAnim)
		{
			// 키프레임 기록 시작
			if (ImGui::Button("Start Record KeyFrame"))
				startKeyframe = true;

			ImGui::InputFloat("Current Animation Speed(Default : 1.0f) : ", &animSP, 0.f, 5.f);
			ImGui::InputFloat("Current Keyframe Position : ", &keyframePosition, 0.f, 2.f);

			if (ImGui::Button("Insert KeyFrame"))
			{
				// TODO
				// 이곳에서 현재 상태의 모든 뼈들의 TransformationMatrix의 상태를 저장해준다.
				// 1. m_SelectedBonesTransfomationMatrix를 가져와 스케일, rotation, position을 저장한다.
				// 2. 회전의 경우 right, up, look을 가져와 쿼터니언으로 만들어 KEYFRAME구조체에 담에 m_SelectedBonesKeyframes 에 insert해준다.
				for (auto& Pair : selectedBones)
				{
					if (nullptr != Pair.second && selectedBonesTransfomationMatrix.end() != selectedBonesTransfomationMatrix.find(Pair.first))
					{
						auto iter = selectedBonesKeyframes.find(Pair.first);

						// 존재 한다면
						if (selectedBonesKeyframes.end() != iter)
						{
							auto iterMatrix = selectedBonesTransfomationMatrix.find(Pair.first);
							if (iterMatrix != selectedBonesTransfomationMatrix.end())
							{
								_float4x4* pMat = (*iterMatrix).second;
								_matrix mat = XMLoadFloat4x4(pMat);

								_float3 vRight, vUp, vLook, vPos;
								SetRightUpLookPosFromTransformationMatrix(vRight, vUp, vLook, vPos, mat);

								_float4 vQuaternion;
								CreateRotationQuaternion(vRight, vUp, vLook, vQuaternion);

								KEYFRAME CurrentKeyframe = {};
								CurrentKeyframe.vPosition = vPos;
								CurrentKeyframe.vRotation = vQuaternion;
								CurrentKeyframe.vScale = _float3{ 1.f, 1.f, 1.f };

								// 위에서 IMGUI로 입력받은 m_fKeyframePosition를 vKeyFramePosition에 넣어준다.
								CurrentKeyframe.vKeyFramePosition = keyframePosition;

								selectedBonesKeyframes.at(Pair.first).push_back(CurrentKeyframe);
							}
						}
						// 존재 하지 않는다면 삽입 후 벡터에 추가한다.
						else
						{
							auto iterMatrix = selectedBonesTransfomationMatrix.find(Pair.first);
							if (iterMatrix != selectedBonesTransfomationMatrix.end())
							{
								_float4x4* pMat = (*iterMatrix).second;
								_matrix mat = XMLoadFloat4x4(pMat);

								_float3 vRight, vUp, vLook, vPos;
								SetRightUpLookPosFromTransformationMatrix(vRight, vUp, vLook, vPos, mat);

								_float4 vQuaternion;
								CreateRotationQuaternion(vRight, vUp, vLook, vQuaternion);

								KEYFRAME CurrentKeyframe = {};
								CurrentKeyframe.vPosition = vPos;
								CurrentKeyframe.vRotation = vQuaternion;
								CurrentKeyframe.vScale = _float3{ 1.f, 1.f, 1.f };
								CurrentKeyframe.vKeyFramePosition = keyframePosition;

								selectedBonesKeyframes.insert({ Pair.first, vector<keyframe>()});
								selectedBonesKeyframes.at(Pair.first).push_back(CurrentKeyframe);
							}
						}
					}
				}
			}

			ImGui::SameLine();

			// 키프레임 기록 종료
			if (ImGui::Button("End Record KeyFrame"))
				startKeyframe = false;

			if (ImGui::RadioButton("IDLE ", saveAnimNameType == 0))
				saveAnimNameType = ANIM_IDLE;
			if (ImGui::RadioButton("WALK", saveAnimNameType == 1))
				saveAnimNameType = ANIM_WALK;
			if (ImGui::RadioButton("PUT", saveAnimNameType == 2))
				saveAnimNameType = ANIM_PUT;
			if (ImGui::RadioButton("DRAW", saveAnimNameType == 3))
				saveAnimNameType = ANIM_DRAW;
			if (ImGui::RadioButton("JUMP", saveAnimNameType == 4))
				saveAnimNameType = ANIM_JUMP;
			if (ImGui::RadioButton("HOME", saveAnimNameType == 5))
				saveAnimNameType = ANIM_HOME;

			if (ImGui::Button("Save KeyFrame To .Anim"))
			{

				if (ANIM_END == saveAnimNameType)
				{
					SHOW_ERROR_MESSAGE("애니매이션 타입 설정해라...");
				}
				else
				{
					if (FAILED(OpenKeyFrameDialog(saveAnimNameType)))
						SHOW_ERROR_MESSAGE(".Anim저장 실패");
					else
						SHOW_ERROR_MESSAGE(".Anim저장 굿");
				}

			}
		}


		// TransformationMatrix를 수정할 준비가 되었다면...
		if (lockAnim && startKeyframe)
		{
			for (auto& Pair : selectedBones)
			{
				if (nullptr != Pair.second)
				{
					// TODO 이곳에서 각 뼈의 RUL을 수정 할 수 있도록 해준다
					string strSliderNameX = "Rot X " + Pair.first;
					string strSliderNameY = "Rot Y " + Pair.first;
					string strSliderNameZ = "Rot Z " + Pair.first;

					auto iter = selectedBonesRadian.find(Pair.first);
					ImGui::SliderFloat(strSliderNameX.c_str(), &(*iter).second[0], -XM_PI, XM_PI, "%.3f deg");
					ImGui::SliderFloat(strSliderNameY.c_str(), &(*iter).second[1], -XM_PI, XM_PI, "%.3f deg");
					ImGui::SliderFloat(strSliderNameZ.c_str(), &(*iter).second[2], -XM_PI, XM_PI, "%.3f deg");

					auto RULiter = selectedBonesRUL.find(Pair.first);
					_matrix RotXMatrix = XMMatrixRotationAxis(XMLoadFloat3(&(*RULiter).second.vRight), (*iter).second[0]);
					_matrix RotYMatrix = XMMatrixRotationAxis(XMLoadFloat3(&(*RULiter).second.vUp), (*iter).second[1]);
					_matrix RotZMatrix = XMMatrixRotationAxis(XMLoadFloat3(&(*RULiter).second.vLook), (*iter).second[2]);

					ImGui::InputFloat(("##" + strSliderNameX).c_str(), &(*iter).second[0], 0.0f, 0.0f, "%.3f");
					ImGui::InputFloat(("##" + strSliderNameY).c_str(), &(*iter).second[1], 0.0f, 0.0f, "%.3f");
					ImGui::InputFloat(("##" + strSliderNameZ).c_str(), &(*iter).second[2], 0.0f, 0.0f, "%.3f");

					_matrix RotationMatrix = RotXMatrix * RotYMatrix * RotZMatrix;

					// 중요한 개념이 들어간다.
					// - 원본 행렬 * RotaionMatrix를 곱하는데 원본 행렬의 각 축을 RotaionMatrix랑 곱해 회전 시킨다.

					auto OriginIter = selectedBonesTransfomationMatrixOrigin.find(Pair.first);
					_matrix matRotation = XMLoadFloat4x4(&(*OriginIter).second) * RotationMatrix;

					auto TransformPtrIter = selectedBonesTransfomationMatrix.find(Pair.first);
					XMStoreFloat4((_float4*)(*TransformPtrIter).second->m[0], matRotation.r[0]);
					XMStoreFloat4((_float4*)(*TransformPtrIter).second->m[1], matRotation.r[1]);
					XMStoreFloat4((_float4*)(*TransformPtrIter).second->m[2], matRotation.r[2]);
				}
			}
		}
		else
		{
			// TODO...
		}
	}

	if (ImGui::RadioButton("Load Type : IDLE ", loadAnimNameType == 0)) loadAnimNameType = ANIM_IDLE;
	if (ImGui::RadioButton("Load Type : WALK", loadAnimNameType == 1)) loadAnimNameType = ANIM_WALK;
	if (ImGui::RadioButton("Load Type : PUT", loadAnimNameType == 2)) loadAnimNameType = ANIM_PUT;
	if (ImGui::RadioButton("Load Type : DRAW", loadAnimNameType == 3)) loadAnimNameType = ANIM_DRAW;
	if (ImGui::RadioButton("Load Type : JUMP", loadAnimNameType == 4)) loadAnimNameType = ANIM_JUMP;

	if (ImGui::Button("Load KeyFrame From .Anim"))
	{
		if (ANIM_END != loadAnimNameType)
		{
			LOADANIMTYPE eType;
			switch (loadAnimNameType)
			{
			case Tool::LevelTool::ANIM_IDLE:
				eType = LOADANIMTYPE::LOADANIM_IDLE;
				break;
			case Tool::LevelTool::ANIM_WALK:
				eType = LOADANIMTYPE::LOADANIM_WALK;
				break;
			case Tool::LevelTool::ANIM_PUT:
				eType = LOADANIMTYPE::LOADANIM_PUT;
				break;
			case Tool::LevelTool::ANIM_DRAW:
				eType = LOADANIMTYPE::LOADANIM_DRAW;
				break;
			case Tool::LevelTool::ANIM_JUMP:
				eType = LOADANIMTYPE::LOADANIM_JUMP;
				break;
			case Tool::LevelTool::ANIM_END:
				break;
			default:
				break;
			}

			playerModel->LoadAnimFile(eType, "1201_Right");
		}
	}


	ImGui::PopID();
}

HRESULT LevelTool::OpenKeyFrameDialog(ANIM_NAME_TYPE eAnimType)
{
	OPENFILENAME ofn;
	WCHAR szFile[256] = { 0 };
	ZeroMemory(&ofn, sizeof(ofn));

	ofn.lStructSize = sizeof(ofn);
	ofn.hwndOwner = nullptr;  // 소유자 창 핸들 (nullptr로 설정하면 기본 창으로 작동)
	ofn.lpstrFile = szFile;
	ofn.nMaxFile = sizeof(szFile);
	ofn.lpstrFilter = L"anim Files\0*.anim\0All Files\0*.*\0";
	ofn.lpstrDefExt = L"anim";  // 기본 확장자

	WCHAR szInitialDir[256] = { 0 };
	// 실행 파일의 전체 경로를 얻어와서 현재 디렉터리를 추출
	WCHAR modulePath[256] = { 0 };
	GetModuleFileName(nullptr, modulePath, sizeof(modulePath) / sizeof(WCHAR));

	// 경로에서 파일 이름 부분을 제거하여 디렉터리만 남기기
	WCHAR* lastSlash = wcsrchr(modulePath, L'\\');
	if (lastSlash)
	{
		*lastSlash = L'\0';  // 마지막 슬래시 이후를 제거하여 디렉터리 경로만 남김
		wcscpy_s(szInitialDir, modulePath);  // 초기 디렉터리에 설정
	}

	ofn.lpstrInitialDir = szInitialDir;  // 초기 디렉터리 설정
	ofn.Flags = OFN_OVERWRITEPROMPT;  // 덮어쓰기 확인

	// 파일 저장 다이얼로그 표시
	if (GetSaveFileName(&ofn) == TRUE)
	{
		_char pFilePath[256];
		WCharToChar(szFile, pFilePath);

		std::filesystem::path path(pFilePath);
		// 1. 확장자 제거하고 순수 파일명만 추출
		std::string fileName = path.stem().string(); // 예: "1201_Right_IDLE"

		string strAnimName;

		// 2. 특정 문자열 "IDLE" 추출
		size_t pos = fileName.rfind("IDLE");
		if (pos != std::string::npos)
		{
			strAnimName = fileName.substr(pos); // "IDLE" 추출
		}
		else
		{
			strAnimName = ""; // "IDLE"이 없을 경우 빈 문자열 반환
		}

		return SaveAnimationKeyFrame(pFilePath, strAnimName, eAnimType);
	}

	return S_OK;
}

HRESULT LevelTool::SaveAnimationKeyFrame(const _char* pFilePath, string strSavefileName, ANIM_NAME_TYPE eAnimType)
{
	ofstream OutFile(pFilePath, ios::out | ios_base::binary);
	if (!OutFile.is_open())
		return E_FAIL;

	AI_ANIMATION_INFO AnimInfo = {};
	AnimInfo.fDuration = 1.f;
	AnimInfo.fTickPerSecond = animSP;
	AnimInfo.iNumChannels = static_cast<_int>(selectedBones.size());		// 채널 개수 저장

	switch (eAnimType)
	{
	case Tool::LevelTool::ANIM_IDLE:
		strcpy_s(AnimInfo.szAnimName, "IDLE");
		break;
	case Tool::LevelTool::ANIM_WALK:
		strcpy_s(AnimInfo.szAnimName, "WALK");
		break;
	case Tool::LevelTool::ANIM_PUT:
		strcpy_s(AnimInfo.szAnimName, "PUT");
		break;
	case Tool::LevelTool::ANIM_DRAW:
		strcpy_s(AnimInfo.szAnimName, "DRAW");
		break;
	case Tool::LevelTool::ANIM_JUMP:
		strcpy_s(AnimInfo.szAnimName, "JUMP");
		break;
	case Tool::LevelTool::ANIM_HOME:
		strcpy_s(AnimInfo.szAnimName, "HOME");
		break;
	case Tool::LevelTool::ANIM_END:
		return E_FAIL;
		break;
	default:
		break;
	}

	AnimInfo.iLenAnimName = static_cast<_int>(strlen(AnimInfo.szAnimName) + 1); // anim 이름 길이 저장
	OutFile.write((_char*)&AnimInfo, sizeof(AI_ANIMATION_INFO));				// 쓴다.

	const _float fTotalTime = 1.f;

	if (selectedBonesName.size() != selectedBones.size())
		return E_FAIL;

	// AnimInfo.szAnimName에 해당하는 채널들의 정보를 쓴다.
	for (auto& val : selectedBonesName)
	{
		AI_CHANNEL_INFO cinfo = {};
		strcpy_s(cinfo.szChannelName, val.c_str());
		cinfo.iBoneIndex = playerModel->GetBoneIndex(cinfo.szChannelName);
		cinfo.iLenChannelName = static_cast<_int>(strlen(cinfo.szChannelName) + 1);
		cinfo.iNumKeyFrame;

		auto iter = selectedBonesKeyframes.find(cinfo.szChannelName);
		if (iter != selectedBonesKeyframes.end())
		{
			_int iSize = static_cast<_int>((*iter).second.size());		// 해당 채널의 키프레임 정보를 쓴다.
			cinfo.iNumKeyFrame = iSize;
		}
		else
			return E_FAIL;

		// 쓴다.
		OutFile.write((_char*)&cinfo, sizeof(AI_CHANNEL_INFO));

		const vector<KEYFRAME>& vecKeyframes = (*iter).second;
		for (const auto& keyframe : vecKeyframes)
		{
			OutFile.write((_char*)&keyframe, sizeof(KEYFRAME));
		}
	}

	OutFile.close();

	animSP = 0.f;

	return S_OK;
}

void LevelTool::SetRightUpLookPosFromTransformationMatrix(_float3& vRight, _float3& vUp, _float3& vLook, _float3& vPos, const _fmatrix& TransformationMatrix)
{
	memcpy(&vRight, &TransformationMatrix.r[0], sizeof(_float3));
	memcpy(&vUp, &TransformationMatrix.r[1], sizeof(_float3));
	memcpy(&vLook, &TransformationMatrix.r[2], sizeof(_float3));
	memcpy(&vPos, &TransformationMatrix.r[3], sizeof(_float3));
}

void LevelTool::CreateRotationQuaternion(const _float3& vRight, const _float3& vUp, const _float3& vLook, _float4& vRotation)
{
	// 회전 행렬 생성
	_float4x4 rotationMatrix;
	rotationMatrix._11 = vRight.x; rotationMatrix._12 = vRight.y; rotationMatrix._13 = vRight.z; rotationMatrix._14 = 0.0f;
	rotationMatrix._21 = vUp.x;    rotationMatrix._22 = vUp.y;    rotationMatrix._23 = vUp.z;    rotationMatrix._24 = 0.0f;
	rotationMatrix._31 = vLook.x;  rotationMatrix._32 = vLook.y;  rotationMatrix._33 = vLook.z;  rotationMatrix._34 = 0.0f;
	rotationMatrix._41 = 0.0f;     rotationMatrix._42 = 0.0f;     rotationMatrix._43 = 0.0f;     rotationMatrix._44 = 1.0f;

	// 회전 행렬을 쿼터니언으로 변환
	_matrix xmMatrix = XMLoadFloat4x4(&rotationMatrix);
	_vector quaternion = XMQuaternionRotationMatrix(xmMatrix);
	XMStoreFloat4(&vRotation, quaternion); // 쿼터니언을 _float4 구조체에 저장
}

void LevelTool::RenderPickedObjectAnimInfo()
{
	ImGui::PushID("Anim Info");
	ImGui::SeparatorText("Anim Info");

	if (0 != numModelAnimations)
	{
		if (ImGui::CollapsingHeader("Model Toggle"))
		{
			ToolPlayer* pPlayer = static_cast<ToolPlayer*>(currentPickedObject.get());

			// ImGui::Text("Num Models: %d ", pPlayer->Get_NumModels());

			if (ImGui::Button("Next Model"))
			{
				model->ResetCurAnimation();
				pPlayer->Increase_ModelNum();
				model = static_cast<Model*>(pPlayer->Get_CurrentModel());
			}

			ImGui::SameLine();

			if (ImGui::Button("Prev Model"))
			{
				pPlayer->Decrease_ModelNum();
				model->ResetCurAnimation();
				model = static_cast<Model*>(pPlayer->Get_CurrentModel());
			}
		}

		if (ImGui::CollapsingHeader("Anim Toggle"))
		{
			ImGui::Text("NumAnimations: %d ", numModelAnimations);


			ImGui::Text("Current Animation Index: %d ", model->GetCurAnimationIndex());


			// 현재 애니매이션 재생
			if (ImGui::Button("Play Current Anim"))
			{
				// 현재 애니매이션 재생 중이라면 replay when playing
				if (model->IsAnimationPlaying())
				{
					model->SetAnimationPlayType(Animation::PLAY_TYPE::REPLAY_WHEN_PLAY);
				}
				// 현재 애니매이션 재생중이 아니라면 그대로 ONCE 재생
				else
				{
					model->SetAnimationPlayType(Animation::PLAY_TYPE::ONCE);
				}
			}

			if (ImGui::Button("Play Next Animation"))
			{
				_int iFrom = model->GetCurAnimationIndex();
				_int iTo = model->GetNextValidAnimationIndex();
				model->SetInterpolationAnimationIndex(iFrom, iTo);
			}
			ImGui::SameLine();

			if (ImGui::Button("Play Prev Animation"))
			{
				_int iFrom = model->GetCurAnimationIndex();
				_int iTo = model->GetPrevValidAnimationIndex();
				model->SetInterpolationAnimationIndex(iFrom, iTo);
			}


			/*if (ImGui::Button("Play Next Animation"))
			{
				m_pModel->ResetCurrentAnimation();
				_int iValidIndex = m_pModel->GetNextValidAnimationIndex();
				m_pModel->SetCurrentAnimationIndex(m_pModel->GetNextValidAnimationIndex());

			}
			ImGui::SameLine();

			if (ImGui::Button("Play Prev Animation"))
			{
				m_pModel->ResetCurrentAnimation();
				m_pModel->SetCurrentAnimationIndex(m_pModel->GetPrevValidAnimationIndex());
			}*/
		}
	}

	ImGui::PopID();
}

void LevelTool::RenderSpawnTriggerInfo()
{

	ImGui::PushID("Spawn Trigger Settings");
	ImGui::SeparatorText("Spawn Trigger Settings");

	// TODO
	if (ImGui::Button("Use Spawn Trigger"))
	{
		useSpawnTrigger ? useSpawnTrigger = false : useSpawnTrigger = true;
	}

	if (useSpawnTrigger)
	{
		static _bool bUsingPicking = false;

		// Enum을 string으로 변환
		static const _char* rotTypeLabels[] = { "Left", "Back", "Right", "Front" };

		// 전역 또는 클래스 멤버 변수 예제
		static _int iSpawnTriggerNumMonsters = 0;
		static ROT_TYPE eSpawnTriggerMonsterRotType = ROT_NONE;

		// 스폰할 몬스터 수
		ImGui::InputInt("Number of Monsters", &iSpawnTriggerNumMonsters);

		// 회전 타입 선택
		static _int rotType = static_cast<_int>(eSpawnTriggerMonsterRotType);
		if (ImGui::Combo("Rotation Type", &rotType, rotTypeLabels, IM_ARRAYSIZE(rotTypeLabels)))
		{
			eSpawnTriggerMonsterRotType = static_cast<ROT_TYPE>(rotType);
		}

		if (ImGui::Button("Set Spawn Trigger Info") && false == bUsingPicking)
		{
			bUsingPicking = true;

			spawnTriggerNumMonsters = iSpawnTriggerNumMonsters;
			spawnTriggerMonsterRotType = eSpawnTriggerMonsterRotType;

			spawnerPickingCount = spawnTriggerNumMonsters;

			spawnerMonsterTypes.clear();
			spawnerMonsterTypes.resize(spawnTriggerNumMonsters);
		}

		if (ImGui::Button("Reset Spawn Trigger Info"))
		{
			bUsingPicking = false;

			iSpawnTriggerNumMonsters = 0;
			eSpawnTriggerMonsterRotType = ROT_NONE;
			spawnTriggerNumMonsters = 0;
			spawnTriggerMonsterRotType = ROT_NONE;
		}

		if (bUsingPicking)
		{


		}



		if (0 == spawnerPickingCount)
		{
			if (ImGui::Button("Save SpawnTrigger And Spawners Infos"))
			{
				SaveCurrentSpawnTriggerInfo();
			}
		}
	}

	ImGui::PopID();
}

void LevelTool::RenderInterMoveInfo()
{
	ImGui::PushID("InterMove Use");
	ImGui::SeparatorText("InterMove Use");


	static _bool bUseInterMove = false;

	// TODO
	if (ImGui::Button("Use InterMove"))
	{
		bUseInterMove ? bUseInterMove = false : bUseInterMove = true;
	}

	if (bUseInterMove)
	{
		static _bool bUsingPicking = false;

		// Enum을 string으로 변환
		static const _char* rotTypeLabels[] = { "Left", "Back", "Right", "Front" };
		static ROT_TYPE eSpawnTriggerMonsterRotType = ROT_NONE;


		// 회전 타입 선택
		static _int rotType = static_cast<_int>(eSpawnTriggerMonsterRotType);
		if (ImGui::Combo("InterMove End Pos Rotation Type", &rotType, rotTypeLabels, IM_ARRAYSIZE(rotTypeLabels)))
		{
			eSpawnTriggerMonsterRotType = static_cast<ROT_TYPE>(rotType);
		}

		if (ImGui::Button("Set InterMove Info") && false == bUsingPicking)
		{
			bUsingPicking = true;
			moveEndPosRotType = eSpawnTriggerMonsterRotType;
			moveEndPosPickingCount = 1;
		}

		if (ImGui::Button("Reset InterMove Trigger Info"))
		{
			bUsingPicking = false;

			eSpawnTriggerMonsterRotType = ROT_NONE;
			moveEndPosRotType = ROT_NONE;
		}

		if (0 == moveEndPosPickingCount)
		{
			if (ImGui::Button("Save Move End Pos"))
			{
				SaveMoveEndPosInfo();
			}
		}
	}

	ImGui::PopID();
}

void LevelTool::AttachPlayerToCamera()
{
	followCameraPos = true;
}

void LevelTool::DetachPlayerFromCamera()
{
	followCameraPos = false;
}

// 스크린 좌표롤 부터 Ray의 시작 위치와 끝 위치를 계산해주는 함수입니다.
void LevelTool::Cal_RayDirAndRayOriginPos(_int iScreenX, _int iScreenY, _vector& vRayDirection, _vector& vRayOriginPos)
{
	// 뷰, 투영(원근) 행렬을 얻어온다.
	_matrix     viewMatrix = gameInstance->GetTransformMatrix(CameraMatrices::DTS::D3DTS_VIEW);
	_matrix     projMatrix = gameInstance->GetTransformMatrix(CameraMatrices::DTS::D3DTS_PROJ);

	// 마우스 클릭 위치를 NDC로 변환
	_float      mouseNDCX = (_float(iScreenX) / _float(g_iWinSizeX)) * 2.f - 1.f; // -1.0 ~ 1.0
	_float      mouseNDCY = 1.f - (_float(iScreenY) / _float(g_iWinSizeY)) * 2.f; // -1.0 ~ 1.0

	// 뷰, 투영 역행렬 계산
	_matrix     invV = XMMatrixInverse(nullptr, viewMatrix);
	_matrix     invP = XMMatrixInverse(nullptr, projMatrix);

	_matrix     invVP = invP * invV;

	// NDC를 월드 공간으로 변환
	// NDC상에서 가장 가까운 곳과 가장 먼 곳의 좌표를 잡아준다.
	_vector     vNearPoint = XMVectorSet(mouseNDCX, mouseNDCY, 0.f, 1.f);
	_vector     vFarPoint = XMVectorSet(mouseNDCX, mouseNDCY, 1.f, 1.f);

	// 이 두 점을 빼면 Ray가 나온다.
	_vector     vWorldNear = XMVector3TransformCoord(vNearPoint, invVP);
	_vector     vWorldFar = XMVector3TransformCoord(vFarPoint, invVP);

	// 뷰 스페이스 변환 행렬의 역행렬의 3행 성분이 카메라 월드 위치이다.
	_matrix     vInvView = XMMatrixInverse(nullptr, viewMatrix);
	_vector     vRayOrigin = vInvView.r[3];
	XMVectorSetW(vRayOrigin, 1.f);

	_float4 vPos;
	XMStoreFloat4(&vPos, vRayOrigin);

	// Ray의 방향을 구해준다.
	_vector     vRayDir = XMVector3Normalize(XMVectorSubtract(vWorldFar, vWorldNear));

	vRayDirection = vRayDir;
	vRayOriginPos = vRayOrigin;
}

_bool LevelTool::Picking(PICKING_TYPE ePickType, SPAWN_TPYE eSpawnType, _int iScreenX, _int iScreenY, _float4& vPickPos, _float& fDistance)
{
	colFloorBoundingBox->SetUsePicking(true);

	_vector vRayOriginPos, vRayDirection;

	Cal_RayDirAndRayOriginPos(iScreenX, iScreenY, vRayDirection, vRayOriginPos);

	GameObject* pObj = nullptr;

	// 바닥 피킹을 원하는 경우
	if (pickOnFloor)
	{
		if (colFloorBoundingBox->Check_Picking(vRayOriginPos, vRayDirection, fDistance, vPickPos))
		{
			if (pickNavMesh)
			{
				return true;
			}
			else if (spawnColCube)
			{
				gameInstance->SpawnObjectAtPickingPos(_uint(LEVEL_TOOL), TEXT("Prototype_GameObject_ColCube"), _uint(LEVEL_TOOL), TEXT("Layer_ColCube"), XMFLOAT3{ vPickPos.x, vPickPos.y, vPickPos.z }, "ColCube", nullptr);
			}
			else if (spawnAABB)
			{
				gameInstance->SpawnObjectAtPickingPos(_uint(LEVEL_TOOL), TEXT("Prototype_GameObject_AABB"), _uint(LEVEL_TOOL), TEXT("Layer_AABB"), XMFLOAT3{ vPickPos.x, vPickPos.y, vPickPos.z }, "AABB", nullptr);
			}

			else if (spawnSpawnTrigger)
			{
				// TODO
				gameInstance->SpawnObjectAtPickingPos(_uint(LEVEL_TOOL), TEXT("Prototype_GameObject_SpawnTrigger"), _uint(LEVEL_TOOL), TEXT("Layer_SpawnTrigger"), _float3{ vPickPos.x, vPickPos.y, vPickPos.z }, "SpawnTrigger", nullptr);
			}

			else if (spawnSpawner)
			{
				if (spawnerPickingCount > 0)
				{
					gameInstance->SpawnObjectAtPickingPos(_uint(LEVEL_TOOL), TEXT("Prototype_GameObject_Spawner"), _uint(LEVEL_TOOL), TEXT("Layer_Spawner"), _float3{ vPickPos.x, vPickPos.y, vPickPos.z }, "Spawner", nullptr);
					spawnerPickingCount--;
				}
			}

			else if (spawnInterMove)
			{
				gameInstance->SpawnObjectAtPickingPos(_uint(LEVEL_TOOL), TEXT("Prototype_GameObject_InterMove"), _uint(LEVEL_TOOL), TEXT("Layer_InterMove"), _float3{ vPickPos.x, vPickPos.y, vPickPos.z }, "InterMove", nullptr);
			}

			else if (spawnInterMoveEndPos)
			{
				if (moveEndPosPickingCount > 0)
				{
					gameInstance->SpawnObjectAtPickingPos(_uint(LEVEL_TOOL), TEXT("Prototype_GameObject_InterMoveEndPos"), _uint(LEVEL_TOOL), TEXT("Layer_InterMoveEndPos"), _float3{ vPickPos.x, vPickPos.y, vPickPos.z }, "InterMove", nullptr);
					moveEndPosPickingCount--;
				}
			}

			else if (spawnMonster01)
			{
				gameInstance->SpawnObjectAtPickingPos(_uint(LEVEL_TOOL), TEXT("Prototype_GameObject_Monster01"), _uint(LEVEL_TOOL), TEXT("Layer_Monster01"), XMFLOAT3{ vPickPos.x, vPickPos.y, vPickPos.z }, "Monster01", nullptr);
			}
			else if (spawnMonster02)
			{
				gameInstance->SpawnObjectAtPickingPos(_uint(LEVEL_TOOL), TEXT("Prototype_GameObject_Monster02"), _uint(LEVEL_TOOL), TEXT("Layer_Monster02"), XMFLOAT3{ vPickPos.x, vPickPos.y, vPickPos.z }, "Monster02", nullptr);

			}
			else if (spawnMonster03)
			{
				gameInstance->SpawnObjectAtPickingPos(_uint(LEVEL_TOOL), TEXT("Prototype_GameObject_Monster03"), _uint(LEVEL_TOOL), TEXT("Layer_Monster03"), XMFLOAT3{ vPickPos.x, vPickPos.y, vPickPos.z }, "Monster03", nullptr);

			}
			else if (spawnMonster04)
			{
				gameInstance->SpawnObjectAtPickingPos(_uint(LEVEL_TOOL), TEXT("Prototype_GameObject_Monster04"), _uint(LEVEL_TOOL), TEXT("Layer_Monster04"), XMFLOAT3{ vPickPos.x, vPickPos.y, vPickPos.z }, "Monster04", nullptr);

			}
			else if (spawnMonster05)
			{
				gameInstance->SpawnObjectAtPickingPos(_uint(LEVEL_TOOL), TEXT("Prototype_GameObject_Monster05"), _uint(LEVEL_TOOL), TEXT("Layer_Monster05"), XMFLOAT3{ vPickPos.x, vPickPos.y, vPickPos.z }, "Monster05", nullptr);

			}
			else if (spawnMonster06)
			{
				gameInstance->SpawnObjectAtPickingPos(_uint(LEVEL_TOOL), TEXT("Prototype_GameObject_Monster06"), _uint(LEVEL_TOOL), TEXT("Layer_Monster06"), XMFLOAT3{ vPickPos.x, vPickPos.y, vPickPos.z }, "Monster06", nullptr);

			}
			else if (spawnMonster07)
			{
				gameInstance->SpawnObjectAtPickingPos(_uint(LEVEL_TOOL), TEXT("Prototype_GameObject_Monster07"), _uint(LEVEL_TOOL), TEXT("Layer_Monster07"), XMFLOAT3{ vPickPos.x, vPickPos.y, vPickPos.z }, "Monster07", nullptr);
			}
			else if (spawnMonster08)
			{
				gameInstance->SpawnObjectAtPickingPos(_uint(LEVEL_TOOL), TEXT("Prototype_GameObject_Monster08"), _uint(LEVEL_TOOL), TEXT("Layer_Monster08"), XMFLOAT3{ vPickPos.x, vPickPos.y, vPickPos.z }, "Monster08", nullptr);
			}
			else if (spawnMonster09)
			{
				gameInstance->SpawnObjectAtPickingPos(_uint(LEVEL_TOOL), TEXT("Prototype_GameObject_Monster09"), _uint(LEVEL_TOOL), TEXT("Layer_Monster09"), XMFLOAT3{ vPickPos.x, vPickPos.y, vPickPos.z }, "Monster09", nullptr);
			}
		}
	}
	// 지형 위에 피킹을 원하는 경우
	else if (pickOnTerrain)
	{
		if (spawnColCube)
		{
			if (terrain->Check_Picking(vRayOriginPos, vRayDirection, fDistance, vPickPos, &pObj))
			{
				if (nullptr != pObj)
				{
					gameInstance->SpawnObjectAtPickingPos(_uint(LEVEL_TOOL), TEXT("Prototype_GameObject_ColCube"), _uint(LEVEL_TOOL), TEXT("Layer_ColCube"), XMFLOAT3{ vPickPos.x, vPickPos.y, vPickPos.z }, nullptr);
				}
			}
		}
		else if (spawnMonster01)
		{
			if (terrain->Check_Picking(vRayOriginPos, vRayDirection, fDistance, vPickPos, &pObj))
			{
				if (nullptr != pObj)
				{
					gameInstance->SpawnObjectAtPickingPos(_uint(LEVEL_TOOL), TEXT("Prototype_GameObject_DefaultMonster01"), _uint(LEVEL_TOOL), TEXT("Layer_DefaultMonster01"), XMFLOAT3{ vPickPos.x, vPickPos.y, vPickPos.z }, nullptr);
				}
			}
		}
	}
	// 특정 오브젝트 피킹 하고 싶은 경우
	else if (pickOnGameObject)
	{
		colFloorBoundingBox->SetUsePicking(false);

		pObj = gameInstance->GetPickedGameObject(LEVEL_TOOL, vRayOriginPos, vRayDirection, fDistance, vPickPos);

		if (nullptr != pObj)
		{
			string ObjTag = pObj->GetObjectTag();

			if (false == strcmp("AABB", ObjTag.c_str()))
			{
				currentPickedObject = pObj ? pObj->shared_from_this() : nullptr;
				currentPickedObjectTransform = static_cast<Transform*>(currentPickedObject->GetComponent(TEXT("Com_Transform")));

				XMStoreFloat4(&currentPickedObjectPos, currentPickedObjectTransform->GetTransformState(Transform::STATE_POS));

				_float3 vScale = currentPickedObjectTransform->ComputeScaled();
				XMStoreFloat3(&currentPickedObjectScale, XMLoadFloat3(&vScale));

				return true;
			}
			// SpawnTrigger라면
			else if (!strcmp("SpawnTrigger", ObjTag.c_str()))
			{
				currentPickedObject = pObj ? pObj->shared_from_this() : nullptr;
				currentPickedObjectTransform = static_cast<Transform*>(currentPickedObject->GetComponent(TEXT("Com_Transform")));

				XMStoreFloat4(&currentPickedObjectPos, currentPickedObjectTransform->GetTransformState(Transform::STATE_POS));

				_float3 vScale = currentPickedObjectTransform->ComputeScaled();
				XMStoreFloat3(&currentPickedObjectScale, XMLoadFloat3(&vScale));

				return true;
			}
			// Spawner라면
			else if (false == strcmp("Spawner", ObjTag.c_str()))
			{
				currentPickedObject = pObj ? pObj->shared_from_this() : nullptr;
				currentPickedObjectTransform = static_cast<Transform*>(currentPickedObject->GetComponent(TEXT("Com_Transform")));

				XMStoreFloat4(&currentPickedObjectPos, currentPickedObjectTransform->GetTransformState(Transform::STATE_POS));

				_float3 vScale = currentPickedObjectTransform->ComputeScaled();
				XMStoreFloat3(&currentPickedObjectScale, XMLoadFloat3(&vScale));

				selectedSpawner = true;

				return true;
			}
			// Spawner라면
			else if (false == strcmp("InterMove", ObjTag.c_str()))
			{
				currentPickedObject = pObj ? pObj->shared_from_this() : nullptr;
				currentPickedObjectTransform = static_cast<Transform*>(currentPickedObject->GetComponent(TEXT("Com_Transform")));

				XMStoreFloat4(&currentPickedObjectPos, currentPickedObjectTransform->GetTransformState(Transform::STATE_POS));

				_float3 vScale = currentPickedObjectTransform->ComputeScaled();
				XMStoreFloat3(&currentPickedObjectScale, XMLoadFloat3(&vScale));

				selectedSpawner = true;

				return true;
			}
			// 플레이어 라면
			else if (0 == strcmp(ObjTag.c_str(), "PLAYER"))
			{
				player = pObj;
				playerTransform = static_cast<Transform*>(player->GetComponent(TEXT("Com_Transform")));
				Component* pModel = player->GetComponent(TEXT("Com_Model"));
				playerModel = static_cast<Model*>(pModel);
			}

			// 이전에 피킹 된게 있고 현재 피킹 된 오브젝트가 다르다면 색변경을 해제한다.
			if (nullptr != currentPickedObject && currentPickedObject.get() != pObj)
			{
				ColBoundingBox* pBB = dynamic_cast<ColBoundingBox*>(currentPickedObject->GetComponent(TEXT("Com_BoundingBox")));
				pBB->SetCurPick(false);

				auto pModel = currentPickedObject->GetComponent(TEXT("Com_Model"));
				if (nullptr == pModel) numModelAnimations = 0;
			}



			currentPickedObject = pObj ? pObj->shared_from_this() : nullptr;
			currentPickedObjectTransform = static_cast<Transform*>(currentPickedObject->GetComponent(TEXT("Com_Transform")));

			Component* pModel = currentPickedObject->GetComponent(TEXT("Com_Model"));
			if (nullptr != pModel)
			{
				model = static_cast<Model*>(pModel);

				auto eType = model->GetModelType();
				if (eType == Model::TYPE::TYPE_ANIM)
				{
					numModelAnimations = model->GetNumAnimations();
				}
			}

			XMStoreFloat4(&currentPickedObjectPos, currentPickedObjectTransform->GetTransformState(Transform::STATE_POS));

			_float3 vScale = currentPickedObjectTransform->ComputeScaled();
			XMStoreFloat3(&currentPickedObjectScale, XMLoadFloat3(&vScale));

			ColBoundingBox* pBB = dynamic_cast<ColBoundingBox*>(currentPickedObject->GetComponent(TEXT("Com_BoundingBox")));
			pBB->SetCurPick(true);

			return true;
		}

		colFloorBoundingBox->SetUsePicking(true);
	}

	colFloorBoundingBox->SetCurPick(false);

	return false;
}

void LevelTool::Set_Current_Picking_Object(GameObject* pObj)
{
	if (nullptr != pObj)
	{
		if (nullptr != currentPickedObject)
		{
			ResetRef(currentPickedObject);
			currentPickedObjectTransform = nullptr;
		}

		currentPickedObject = pObj ? pObj->shared_from_this() : nullptr;
		currentPickedObjectTransform = static_cast<Transform*>(currentPickedObject->GetComponent(TEXT("Com_Transform")));


		_vector vPos = currentPickedObjectTransform->GetTransformState(Transform::STATE_POS);

		_float4 vtmpPos;
		XMStoreFloat4(&vtmpPos, vPos);

		currentPickedObjectPos.x = vtmpPos.x;
		currentPickedObjectPos.y = vtmpPos.y;
		currentPickedObjectPos.z = vtmpPos.z;
	}
}

void LevelTool::PickCellLines()
{
	// 마우스 스크린 좌표
	POINT ptMousePos;
	GetCursorPos(&ptMousePos);
	ScreenToClient(g_hWnd, &ptMousePos);

	_float4					vPickedPos{ 0.f, 0.f, 0.f, 0.f };
	_float					fDist = 0.f;

	// 한번도 누른 적이 없을 때
	if (FIRST == (cellClickCount % CL_END))
	{
		if (IsPickClick())
		{
			// LINE_AB 생성
			cellLines.push_back(CreateCellLine());

			Picking(pickingType, spawnType, ptMousePos.x, ptMousePos.y, vPickedPos, fDist);

			// LINE_AB의 점 A에 가까운 점이 있는지 찾는다.
			FindClosetCellPos(vPickedPos);

			// 현재 찍은 점의 좌표를 LINE_AB의 시점으로 넣는다.
			cellPositions.push_back(XMLoadFloat4(&vPickedPos));

			// LINE_AB의 시점, 종점을 설정한다.
			cellLines.back()->SetStartEndLinePos(cellPositions.back(), cellPositions.back());

			++cellClickCount;
		}
	}
	else if (SECOND == (cellClickCount % CL_END))
	{
		// 클릭 중이 아니라면
		if (Picking(pickingType, spawnType, ptMousePos.x, ptMousePos.y, vPickedPos, fDist))
		{
			FindClosetCellPos(vPickedPos);
			currentCellLineEndPos = XMLoadFloat4(&vPickedPos);

			// LINE_AB의 시점 종점을 업데이트 한다.
			cellLines[cellClickCount - 1]->UpdateLine(cellPositions[cellClickCount - 1], currentCellLineEndPos);
		}

		if (IsPickClick())
		{
			FindClosetCellPos(vPickedPos);

			cellLines.back()->SetStartEndLinePos(cellPositions[cellClickCount - 1], XMLoadFloat4(&vPickedPos));
			cellPositions.push_back(XMLoadFloat4(&vPickedPos));
			cellLines.push_back(CreateCellLine());
			cellLines.back()->SetStartEndLinePos(XMLoadFloat4(&vPickedPos), XMLoadFloat4(&vPickedPos));
			++cellClickCount;
		}
	}
	else if (THIRD == (cellClickCount % CL_END))
	{
		if (Picking(pickingType, spawnType, ptMousePos.x, ptMousePos.y, vPickedPos, fDist))
		{
			FindClosetCellPos(vPickedPos);
			currentCellLineEndPos = XMLoadFloat4(&vPickedPos);
			// LINE_AB의 시점 종점을 업데이트 한다.
			cellLines[cellClickCount - 1]->UpdateLine(cellPositions[cellClickCount - 1], currentCellLineEndPos);
		}

		if (IsPickClick())
		{
			FindClosetCellPos(vPickedPos);
			// B점의 Start End 점을 설정해준다.
			cellLines.back()->SetStartEndLinePos(cellPositions[cellClickCount - 1], XMLoadFloat4(&vPickedPos));

			// C점 생성
			cellLines.push_back(CreateCellLine());

			// C점의 시작점을 m_CellPositions에 넣는다.
			cellPositions.push_back(XMLoadFloat4(&vPickedPos));

			// C점의 끝점을 찾는다.
			_vector vCPointEndPos = cellPositions[cellClickCount - 2];
			_float4 vPointCEndPos;
			XMStoreFloat4(&vPointCEndPos, vCPointEndPos);
			FindClosetCellPos(vPointCEndPos);
			vCPointEndPos = XMLoadFloat4(&vPointCEndPos);

			// C점의 끝점을 찾아서 연결한다.
			cellLines.back()->SetStartEndLinePos(cellPositions.back(), vCPointEndPos);
			currentCellLineEndPos = vCPointEndPos;
			++cellClickCount;

			// true라면 내가 제대로 찍었고
			if (IsLeftHandedCross())
			{
				// 문제 없다.
			}
			// false라면 제대로 안찍어서 좌표가 변경되었다. <- 알아서 변경해주었기 때문에 큰 문제는 없다.
			else
			{
				// 제대로 안찍어서 보정 되었다.
			}
		}
	}

	if (FIRST == (cellClickCount % CL_END) || SECOND == (cellClickCount % CL_END))
	{
		if (false == cellLines.empty())
			cellLines[cellClickCount - 1]->UpdateLine(cellPositions[cellClickCount - 1], currentCellLineEndPos);
	}
}

void LevelTool::RenderCellLine()
{
	for (_int i = 0; i < cellLines.size(); ++i)
	{
		gameInstance->AddRenderObject(Renderer::RG_UI, cellLines[i]);
		// m_CellLines[i]->Render();
	}
}

CellLine* LevelTool::CreateCellLine()
{
	gameInstance->AddGameObjectToLayer(_uint(LEVEL_TOOL), TEXT("Prototype_GameObject_CellLine"), _uint(LEVEL_TOOL), TEXT("Layer_CellLine"), nullptr);

	obj = gameInstance->FindLastObjectInLayer(LEVEL_TOOL, LEVEL_TOOL, TEXT("Layer_CellLine"));
	if (nullptr != obj)
	{
		return dynamic_cast<CellLine*>(obj);
	}
	return nullptr;
}

void LevelTool::FindClosetCellPos(_float4& vSrc)
{
	_float4 vDst;

	for (_vector vPos : cellPositions)
	{
		XMStoreFloat4(&vDst, vPos);

		if (AlmostEqual(vSrc.x, vDst.x, 0.3f) && AlmostEqual(vSrc.y, vDst.y, 0.3f) && AlmostEqual(vSrc.z, vDst.z, 0.3f))
			vSrc = vDst;
	}
}

_bool LevelTool::IsLeftHandedCross()
{
	_vector vPointA, vPointB, vPointC;
	vPointA = cellPositions[cellClickCount - 3];
	vPointB = cellPositions[cellClickCount - 2];
	vPointC = cellPositions[cellClickCount - 1];

	_float4 vPA, vPB, vPC;
	XMStoreFloat4(&vPA, vPointA);
	XMStoreFloat4(&vPB, vPointB);
	XMStoreFloat4(&vPC, vPointC);

	// (A) .
	//	   |\
	// (B) .ㅡ. (C)

	_vector vLineAB = vPointB - vPointA; // 점 B를 향하는 벡터
	_vector vLineBC = vPointC - vPointB; // 점 C를 향하는 벡터

	// 정규화를 수행한다.
	vLineAB = XMVector3Normalize(vLineAB);
	vLineBC = XMVector3Normalize(vLineBC);

	// 두 벡터를 외적하여 나온 벡터의 Y성분을 가져온다. 이때 양수라면 왼손좌표계에 맞게 ABC를 찍은 것이고 그렇지 않다면 반시계 방향으로 찍은 것이다.
	// 두 벡터의 외적은 두 벡터에 수직인 새로운 벡터를 생성, 외적의 방향은 오른손 법칙 또는 왼손 법칙에 따라 결정
	// 외적의 Y성분은 삼각형의 방향을 나타낸다. 양수인 경우 시계방향으로 감겨 있고, 음수인 경우 반시계 방향 (잘못된 경우)
	_float fCross = XMVectorGetY(XMVector3Cross(vLineAB, vLineBC));

	// 음수라면 왼손 좌표게에 맞게 좌표를 설정하지 않은 것이다.
	if (fCross <  0.f)
	{
		// B C 두 좌표를 스왑만 해준다.
		swap(cellPositions[cellClickCount - 2], cellPositions[cellClickCount - 1]);
		return false;
	}

	return true;
}

HRESULT LevelTool::ExportNavMesh()
{
	ofstream OutFile("../Bin/DataFiles/NavMesh.dat", ios::out | ios_base::binary);
	if (!OutFile.is_open())
		return E_FAIL;

	for (_int i = 0; i < cellPositions.size(); ++i)
		OutFile.write((_char*)&cellPositions[i], sizeof(_vector));

	OutFile.close();

	return S_OK;
}

void LevelTool::ResetCellLine()
{
	cellPositions.clear();

	for (_int i = 0; i < cellLines.size(); ++i)
	{
		if (nullptr != cellLines[i])
		{
			gameInstance->RemoveObject(LEVEL_TOOL, cellLines[i]);
			cellLines[i] = nullptr;
		}
	}

	cellLines.clear();

	cellClickCount = 0;
}

_vector LevelTool::MeshPicking(_int iScreenX, _int iScreenY, _float4& vPickPos, _float& fDistance)
{
	_vector vRayOriginPos, vRayDirection;
	Cal_RayDirAndRayOriginPos(iScreenX, iScreenY, vRayDirection, vRayOriginPos);

	if (nullptr != stage01)
	{
		_vector vHitPos = stage01->FindHitPos(vRayOriginPos, vRayDirection, fDistance);
		return vHitPos;
	}
}

void LevelTool::RenderMonsterBonesFromXML()
{
	ImGui::PushID("MonsterBone Hierarchy");
	ImGui::SeparatorText("MonsterBone Hierarchy");

	RenderBones(rootBoneMonster01, monster01);
	RenderBones(rootBoneMonster02, monster02);

	ImGui::PopID();
}

void LevelTool::SaveAABBInfo()
{
	Layer* pLayer = gameInstance->FindLayer(LEVEL_TOOL, TEXT("Layer_AABB"));
	if (nullptr != pLayer)
	{
		vector<pair<_float3, _float3>> AABBs;
		list<GameObject*> AABBList = pLayer->GetGameObjectList();
		for (auto pObj : AABBList)
		{
			_vector vPos;
			_vector vEx;
			if (nullptr != pObj->GetComponent(TEXT("Com_Transform")))
			{
				// CTransform* pT = dynamic_cast<CTransform*>(pObj->GetComponent(TEXT("Com_Transform")));
				// vPos = pT->GetTransformState(CTransform::STATE_POS);
			}

			if (nullptr != pObj->GetComponent(TEXT("Com_Collider")))
			{
				Collider* pCol = dynamic_cast<Collider*>(pObj->GetComponent(TEXT("Com_Collider")));
				const Bounding* pB = pCol->GetBounding();
				const BoundingAABB* pAABB = dynamic_cast<const BoundingAABB*>(pB);
				vEx = XMLoadFloat3(&pAABB->GetBounding()->Extents);
				vPos = XMLoadFloat3(&pAABB->GetBounding()->Center);
			}

			_float3 vAABBPos;
			XMStoreFloat3(&vAABBPos, vPos);

			_float3 vAABBEx;
			XMStoreFloat3(&vAABBEx, vEx);
			AABBs.push_back({ vAABBPos, vAABBEx });
		}

		// TODO

		ofstream OutFile("../Bin/DataFiles/AABB.dat", ios::out | ios_base::binary);
		if (!OutFile.is_open())
			return;

		_int iSize = (_int)AABBs.size();
		OutFile.write((_char*)&iSize, sizeof(_int));
		for (_int i = 0; i < AABBs.size(); ++i)
		{
			_float3 vPos = AABBs[i].first;
			_float3 vEx = AABBs[i].second;
			OutFile.write((_char*)&vPos, sizeof _float3);
			OutFile.write((_char*)&vEx, sizeof _float3);
		}

		OutFile.close();
	}
}

void LevelTool::SaveCurrentSpawnTriggerInfo()
{
	_int iSpawnerCount = spawnTriggerNumMonsters;
	_int eRotType = static_cast<_int>(spawnTriggerMonsterRotType);

	ofstream OutFile("../Bin/DataFiles/SpawnTrigger.dat", ios::out | ios_base::binary);
	if (!OutFile.is_open())
	{
		SHOW_ERROR_MESSAGE("SaveCurrentSpawnTriggerInfo Error!");
		return;
	}

	SpawnTrigger* pST = static_cast<SpawnTrigger*>(gameInstance->FindLastObjectInLayer(LEVEL_TOOL, LEVEL_TOOL, TEXT("Layer_SpawnTrigger")));
	if (false == pST->IsUsed())
	{
		pST->SetUse();
	}
	else
	{
		SHOW_ERROR_MESSAGE("SaveCurrentSpawnTriggerInfo CSpawnTrigger Error!");
		return;
	}

	_vector vCenter;
	_vector vExtents;

	if (nullptr != pST->GetComponent(TEXT("Com_Collider")))
	{
		Collider* pCol = dynamic_cast<Collider*>(pST->GetComponent(TEXT("Com_Collider")));
		const Bounding* pB = pCol->GetBounding();
		const BoundingAABB* pAABB = dynamic_cast<const BoundingAABB*>(pB);
		vExtents = XMLoadFloat3(&pAABB->GetBounding()->Extents);
		vCenter = XMLoadFloat3(&pAABB->GetBounding()->Center);
	}

	// SpawnTrigger 정보를 쓴다.
	OutFile.write((_char*)&iSpawnerCount, sizeof _int);
	OutFile.write((_char*)&eRotType, sizeof _int);
	OutFile.write((_char*)&vCenter, sizeof _vector);
	OutFile.write((_char*)&vExtents, sizeof _vector);


	// Spawner 정보를 쓴다.
	Layer* pLayer = gameInstance->FindLayer(LEVEL_TOOL, TEXT("Layer_Spawner"));
	if (nullptr != pLayer)
	{
		auto ObjList = pLayer->GetGameObjectList();

		for (auto& pObj : ObjList)
		{
			Spawner* pSpawner = static_cast<Spawner*>(pObj);
			if (false == pSpawner->IsUsed())
			{
				Transform* pTranCom = static_cast<Transform*>(pSpawner->GetComponent(TEXT("Com_Transform")));
				_vector vPos = pTranCom->GetTransformState(Transform::STATE_POS);
				SPAWN_MONSTER_TYPE eType = pSpawner->GetSpawnMonsterType();
				_int iSpawnType = static_cast<_int>(eType);

				OutFile.write((_char*)&vPos, sizeof _vector);
				OutFile.write((_char*)&iSpawnType, sizeof _int);

				pSpawner->SetUse();
			}
		}
	}

	spawnTriggerMonsterRotType = ROT_TYPE::ROT_NONE;
	spawnTriggerNumMonsters = 0;

	OutFile.close();
}

void LevelTool::SaveMoveEndPosInfo()
{
	_int iSpawnerCount = spawnTriggerNumMonsters;
	_int eRotType = static_cast<_int>(moveEndPosRotType);

	ofstream OutFile("../Bin/DataFiles/InterMove.dat", ios::out | ios_base::binary);
	if (!OutFile.is_open())
	{
		SHOW_ERROR_MESSAGE("Save Current InterMove Error!");
		return;
	}

	SpawnTrigger* pST = static_cast<SpawnTrigger*>(gameInstance->FindLastObjectInLayer(LEVEL_TOOL, LEVEL_TOOL, TEXT("Layer_InterMove")));
	if (false == pST->IsUsed())
	{
		pST->SetUse();
	}
	else
	{
		SHOW_ERROR_MESSAGE("Save Current InterMove Error!");
		return;
	}

	_vector vCenter;
	_vector vExtents;

	if (nullptr != pST->GetComponent(TEXT("Com_Collider")))
	{
		Collider* pCol = dynamic_cast<Collider*>(pST->GetComponent(TEXT("Com_Collider")));
		const Bounding* pB = pCol->GetBounding();
		const BoundingAABB* pAABB = dynamic_cast<const BoundingAABB*>(pB);
		vExtents = XMLoadFloat3(&pAABB->GetBounding()->Extents);
		vCenter = XMLoadFloat3(&pAABB->GetBounding()->Center);
	}

	// SpawnTrigger 정보를 쓴다.
	OutFile.write((_char*)&iSpawnerCount, sizeof _int);
	OutFile.write((_char*)&eRotType, sizeof _int);
	OutFile.write((_char*)&vCenter, sizeof _vector);
	OutFile.write((_char*)&vExtents, sizeof _vector);


	// Spawner 정보를 쓴다.
	Layer* pLayer = gameInstance->FindLayer(LEVEL_TOOL, TEXT("Layer_InterMoveEndPos"));
	if (nullptr != pLayer)
	{
		auto ObjList = pLayer->GetGameObjectList();

		for (auto& pObj : ObjList)
		{
			Spawner* pSpawner = static_cast<Spawner*>(pObj);
			if (false == pSpawner->IsUsed())
			{
				Transform* pTranCom = static_cast<Transform*>(pSpawner->GetComponent(TEXT("Com_Transform")));
				_vector vPos = pTranCom->GetTransformState(Transform::STATE_POS);
				SPAWN_MONSTER_TYPE eType = pSpawner->GetSpawnMonsterType();
				_int iSpawnType = static_cast<_int>(eType);

				OutFile.write((_char*)&vPos, sizeof _vector);
				OutFile.write((_char*)&iSpawnType, sizeof _int);

				pSpawner->SetUse();
			}
		}
	}

	moveEndPosRotType = ROT_TYPE::ROT_NONE;
	moveEndPosPickingCount = 0;

	OutFile.close();
}


unique_ptr<LevelTool> LevelTool::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	auto pInst = make_unique<LevelTool>(pDevice, pContext);

	if (FAILED(pInst->Initialize()))
	{
		SHOW_ERROR_MESSAGE("Failed to Created : CLevel_Tool");
		return nullptr;
	}

	return pInst;
}

LevelTool::~LevelTool()
{

	ImGui_ImplDX11_Shutdown();
	ImGui_ImplWin32_Shutdown();
	ImGui::DestroyContext();

	ResetRef(colFloor);
	colFloorBoundingBox = nullptr;
	ResetRef(tempWater);
}
