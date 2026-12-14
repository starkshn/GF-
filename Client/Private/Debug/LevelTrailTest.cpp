#include "pch.h"
#ifdef _DEBUG
#include "LevelTrailTest.h"
#include "GameControls.h"
#include "EffectManager.h"
#include "GameInstance.h"
#include "PartObject.h"
#include "Model.h"
#include "Shader.h"
#include "SwordTrail.h"
#include "PiercingSwingTrail.h"
#include "VIBufferTrail.h"
#pragma push_macro("new")
#undef new
#include "DirectXTK/PrimitiveBatch.h"
#include "DirectXTK/VertexTypes.h"
#include "DirectXTK/Effects.h"
#include "DirectXTK/WICTextureLoader.h"
#pragma pop_macro("new")
#pragma comment(lib, "DirectXTKd.lib")
#include "imgui.h"

namespace Client
{
	// Own model and animation state. No Monster AI, damage or movement.
	class TrailTestModel final : public PartObject
	{
	public:
		TrailTestModel(ID3D11Device* device, ID3D11DeviceContext* context) : PartObject(device, context) {}
		shared_ptr<GameObject> Clone(void* arg) override
		{
			auto object = make_shared<TrailTestModel>(device.Get(), deviceContext.Get());
			if (FAILED(object->Initialize(arg))) return nullptr;
			return object;
		}
		HRESULT Initialize(void* arg) override
		{
			modelIndex = *static_cast<int*>(arg);
			PARTOBJECT_DESC desc = {};
			desc.iLevelIndex = LEVEL_GLOBAL;
			desc.strObjectTag = "TrailTestModel";
			if (FAILED(PartObject::Initialize(&desc))) return E_FAIL;
			const wchar_t* modelTag = modelIndex == 0 ? L"Prototype_Component_Model_Monster01" : L"Prototype_Component_Model_Monster02";
			if (FAILED(AddComponent(LEVEL_GLOBAL, modelTag, L"Com_Model", reinterpret_cast<Component**>(&model)))) return E_FAIL;
			if (FAILED(AddComponent(LEVEL_GLOBAL, L"Prototype_Component_Shader_VtxAnimMesh", L"Com_Shader", reinterpret_cast<Component**>(&shader)))) return E_FAIL;
			socket = model->GetBoneCombinedMatrix("Bip001 Prop1");
			if (!socket) return E_FAIL;
			attackIndex = modelIndex == 0 ? 13 : 15;
			if (model->GetNumAnimations() <= attackIndex) return E_FAIL;
			for (int i = 0; i < model->GetNumAnimations(); ++i)
			{
			    string name = model->GetAnimationName(i);
			    if (name.empty()) name = "Animation";
			    if (i == 0) name = "Idle";
			    if (i == attackIndex) name = modelIndex == 0 ? "Sword slash (Trail)" : "Spear rush (Trail)";
			    model->SetAnimationName(i, to_string(i) + " | " + name);
			}
			auto* attack = model->GetAnimation(attackIndex);
			const float duration = attack->GetDurationSeconds();
			if (duration <= 0.f) return E_FAIL;
			trailStartTime = modelIndex == 0 ? SwordTrail::SoldierStart : PiercingSwingTrail::SoldierStart;
			trailEndTime = modelIndex == 0 ? SwordTrail::SoldierEnd : PiercingSwingTrail::SoldierEnd;

			Effect::EFFECT_DESC effectDesc = {};
			effectDesc.iLevelIndex = LEVEL_GLOBAL;
			effectDesc.fMaxLifeTime = duration + 1.f;
			effectDesc.strObjectTag = "TrailTestEffect";
			if (modelIndex == 0) trail = make_shared<SwordTrail>(device.Get(), deviceContext.Get());
			else trail = make_shared<PiercingSwingTrail>(device.Get(), deviceContext.Get());
			if (FAILED(trail->Initialize(&effectDesc))) return E_FAIL;
			// One opaque blue pixel: show the full trail surface without a texture mask.
			const unsigned char bluePixel[4] = { 0, 64, 255, 255 };
			D3D11_TEXTURE2D_DESC textureDesc = {};
			textureDesc.Width = textureDesc.Height = 1;
			textureDesc.MipLevels = textureDesc.ArraySize = 1;
			textureDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
			textureDesc.SampleDesc.Count = 1;
			textureDesc.Usage = D3D11_USAGE_IMMUTABLE;
			textureDesc.BindFlags = D3D11_BIND_SHADER_RESOURCE;
			D3D11_SUBRESOURCE_DATA textureData = {};
			textureData.pSysMem = bluePixel;
			textureData.SysMemPitch = sizeof(bluePixel);
			ComPtr<ID3D11Texture2D> blueTexture;
			if (FAILED(device->CreateTexture2D(&textureDesc, &textureData, blueTexture.GetAddressOf()))) return E_FAIL;
			if (FAILED(device->CreateShaderResourceView(blueTexture.Get(), nullptr, blueTrailTexture.GetAddressOf()))) return E_FAIL;
			trail->SetTrailTexture(GameTrailTexture(), true);
			trailBuffer = dynamic_cast<VIBufferTrail*>(trail->GetComponent(L"Com_VIBuffer"));
			if (!trailBuffer) return E_FAIL;
			if (modelIndex == 0)
				SwordTrail::SetSoldierDefaults(*trailBuffer);
			defaultLifeTime = trailBuffer->GetLifeTime();
			defaultHighPosition = trailBuffer->GetLocalHighPosition();
			defaultLowPosition = trailBuffer->GetLocalLowPosition();

			debugBatch = make_unique<PrimitiveBatch<VertexPositionColor>>(deviceContext.Get());
			debugEffect = make_unique<BasicEffect>(device.Get());
			debugEffect->SetVertexColorEnabled(true);
			const void* shaderCode = nullptr;
			size_t shaderSize = 0;
			debugEffect->GetVertexShaderBytecode(&shaderCode, &shaderSize);
			if (FAILED(device->CreateInputLayout(VertexPositionColor::InputElements, VertexPositionColor::InputElementCount, shaderCode, shaderSize, &debugLayout))) return E_FAIL;
			D3D11_DEPTH_STENCIL_DESC depthDesc = {};
			depthDesc.DepthEnable = FALSE;
			depthDesc.DepthFunc = D3D11_COMPARISON_ALWAYS;
			if (FAILED(device->CreateDepthStencilState(&depthDesc, &debugDepth))) return E_FAIL;
			depthDesc.DepthEnable = TRUE;
			depthDesc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ALL;
			depthDesc.DepthFunc = D3D11_COMPARISON_LESS_EQUAL;
			if (FAILED(device->CreateDepthStencilState(&depthDesc, &floorDepth))) return E_FAIL;
			D3D11_RASTERIZER_DESC rasterDesc = {};
			rasterDesc.FillMode = D3D11_FILL_SOLID;
			rasterDesc.CullMode = D3D11_CULL_NONE;
			rasterDesc.DepthClipEnable = TRUE;
			if (FAILED(device->CreateRasterizerState(&rasterDesc, &floorRaster))) return E_FAIL;
			animationIndex = attackIndex;
			Replay();
			return S_OK;
		}
		void Replay()
		{
			trail->ForceDeActive();
			trailBuffer->ResetTrailBuffers();
			trailSamples = 0;

			model->ResetInterpolation();
			model->SetCurAnimationIndex(animationIndex);
			model->SetAnimationPlayType(Animation::ONCE);
			model->ResetCurAnimation();
			model->UpdateAnimation(0.f);
			playing = true;
			finished = false;
			UpdateSocket();
		}
		void SeekTime(float time)
		{
			trail->ForceDeActive();
			trailBuffer->ResetTrailBuffers();
			trailSamples = 0;
			model->ResetInterpolation();
			model->ResetCurAnimation();
			finished = !model->UpdateAnimation(time);
			playing = false;
			UpdateSocket();
		}
		void UpdateSocket()
		{
			_matrix socketMatrix = XMLoadFloat4x4(socket);
			for (int i = 0; i < 3; ++i) socketMatrix.r[i] = XMVector3Normalize(socketMatrix.r[i]);
			// Same offsets as MonsterWeapon01::Update and MonsterWeapon02::Update.
			_matrix weaponLocal = XMMatrixScaling(0.1f, 0.1f, 0.1f) * XMMatrixTranslation(0.f, modelIndex == 0 ? -0.12f : -0.15f, modelIndex == 0 ? -1.f : -2.f);
			XMStoreFloat4x4(&worldMatrix, weaponLocal * socketMatrix * transformCom->GetWorldMatrix());
			_float3 localHigh = trailBuffer->GetLocalHighPosition();
			_float3 localLow = trailBuffer->GetLocalLowPosition();
			_matrix trailWorld = GetSocketWorldMatrix();
			if (modelIndex == 0)
			{
				auto* trailTransform = static_cast<Transform*>(trail->GetComponent(L"Com_Transform"));
				trailWorld = trailTransform->GetWorldMatrix() * trailWorld;
			}
			_vector high = XMVector3TransformCoord(XMLoadFloat3(&localHigh), trailWorld);
			_vector low = XMVector3TransformCoord(XMLoadFloat3(&localLow), trailWorld);
			XMStoreFloat3(&cubePositions[0], high);
			XMStoreFloat3(&cubePositions[1], low);
		}
		void Update(_float deltaTime) override
		{
			if (playing)
			{
				if (finished)
				{
					if (loop) Replay();
					else playing = false;
				}
				if (playing)
				{
					const float step = deltaTime * speed;
					const bool animationPlaying = model->UpdateAnimation(step);
					UpdateSocket();
					const float time = model->GetAnimation(animationIndex)->GetCurTimeSeconds();
					if (animationIndex == attackIndex && time >= trailStartTime && time < trailEndTime)
					{
						if (!trail->IsActive())
						{
							trail->SetOwner(this);
							trail->Active();
						}
						trail->Update(step);
						++trailSamples;
					}
					else if (trail->IsActive())
					{
						trail->ForceDeActive();
						trailBuffer->ResetTrailBuffers();
						trailSamples = 0;
					}
					finished = !animationPlaying;
				}
			}
			gameInstance->AddRenderObject(Renderer::RG_NONBLEND, this);
			if (showTrail && !wireframeTrail && trailSamples >= 2) trail->LateUpdate(0.f);
		}
		HRESULT Render() override
		{
			_float4x4 modelWorld = *transformCom->GetWorldMatrixPtr();
			_float4x4 view = gameInstance->GetTransformMatrixFloat4x4(CameraMatrices::D3DTS_VIEW);
			_float4x4 projection = gameInstance->GetTransformMatrixFloat4x4(CameraMatrices::D3DTS_PROJ);
			if (FAILED(shader->BindMatrix("g_WorldMatrix", &modelWorld))) return E_FAIL;
			if (FAILED(shader->BindMatrix("g_ViewMatrix", &view))) return E_FAIL;
			if (FAILED(shader->BindMatrix("g_ProjMatrix", &projection))) return E_FAIL;
			for (_uint i = 0; i < model->GetNumMeshes(); ++i)
			{
				if (FAILED(model->BindMaterial(shader, "g_DiffuseTexture", i, aiTextureType_DIFFUSE))) return E_FAIL;
				if (FAILED(model->BindBoneMatrices(shader, "g_BoneMatrices", i))) return E_FAIL;
				if (FAILED(shader->ApplyPass(SkinnedMeshPass::GBufferWithOutlineMask))) return E_FAIL;
				if (FAILED(model->Render(i))) return E_FAIL;
			}
			return S_OK;
		}
		void DrawFloor()
		{
			deviceContext->OMSetDepthStencilState(floorDepth.Get(), 0);
			deviceContext->RSSetState(floorRaster.Get());
			deviceContext->OMSetBlendState(nullptr, nullptr, 0xffffffff);
			deviceContext->GSSetShader(nullptr, nullptr, 0);
			debugEffect->SetWorld(XMMatrixIdentity());
			debugEffect->SetView(gameInstance->GetTransformMatrix(CameraMatrices::D3DTS_VIEW));
			debugEffect->SetProjection(gameInstance->GetTransformMatrix(CameraMatrices::D3DTS_PROJ));
			debugEffect->Apply(deviceContext.Get());
			deviceContext->IASetInputLayout(debugLayout.Get());
			const _vector floorColor = XMVectorSet(0.18f, 0.18f, 0.18f, 1.f);
			VertexPositionColor a(XMVectorSet(-50.f, 0.f, -50.f, 1.f), floorColor);
			VertexPositionColor b(XMVectorSet(-50.f, 0.f, 50.f, 1.f), floorColor);
			VertexPositionColor c(XMVectorSet(50.f, 0.f, 50.f, 1.f), floorColor);
			VertexPositionColor d(XMVectorSet(50.f, 0.f, -50.f, 1.f), floorColor);
			debugBatch->Begin();
			debugBatch->DrawTriangle(a, b, c);
			debugBatch->DrawTriangle(a, c, d);
			for (int i = -50; i <= 50; ++i)
			{
				const float shade = i % 5 == 0 ? 0.36f : 0.25f;
				_vector color = XMVectorSet(shade, shade, shade, 1.f);
				debugBatch->DrawLine(VertexPositionColor(XMVectorSet(float(i), 0.002f, -50.f, 1.f), color), VertexPositionColor(XMVectorSet(float(i), 0.002f, 50.f, 1.f), color));
				debugBatch->DrawLine(VertexPositionColor(XMVectorSet(-50.f, 0.002f, float(i), 1.f), color), VertexPositionColor(XMVectorSet(50.f, 0.002f, float(i), 1.f), color));
			}
			debugBatch->End();
		}

		HRESULT DrawTrailWireframe()
		{
			if (!showTrail || !wireframeTrail || !trail->IsActive() || trailSamples < 2) return S_OK;
			auto* trailShader = dynamic_cast<Shader*>(trail->GetComponent(L"Com_Shader"));
			auto* trailTransform = dynamic_cast<Transform*>(trail->GetComponent(L"Com_Transform"));
			if (!trailShader || !trailTransform) return E_FAIL;
			_float4x4 view = gameInstance->GetTransformMatrixFloat4x4(CameraMatrices::D3DTS_VIEW);
			_float4x4 projection = gameInstance->GetTransformMatrixFloat4x4(CameraMatrices::D3DTS_PROJ);
			if (FAILED(trailTransform->BindShaderResource(trailShader, "g_WorldMatrix"))) return E_FAIL;
			if (FAILED(trailShader->BindMatrix("g_ViewMatrix", &view))) return E_FAIL;
			if (FAILED(trailShader->BindMatrix("g_ProjMatrix", &projection))) return E_FAIL;
			if (FAILED(trailShader->ApplyPass(TimedTrailPass::Wireframe))) return E_FAIL;
			if (FAILED(trailBuffer->BindBufferDesc())) return E_FAIL;
			return trailBuffer->Render();
		}
		void DrawCubes()
		{
			if (!showCubes) return;
			ComPtr<ID3D11DepthStencilState> previousDepth;
			UINT reference = 0;
			deviceContext->OMGetDepthStencilState(&previousDepth, &reference);
			deviceContext->OMSetDepthStencilState(debugDepth.Get(), 0);
			deviceContext->RSSetState(nullptr);
			deviceContext->GSSetShader(nullptr, nullptr, 0);
			deviceContext->OMSetBlendState(nullptr, nullptr, 0xffffffff);
			debugEffect->SetWorld(XMMatrixIdentity());
			debugEffect->SetView(gameInstance->GetTransformMatrix(CameraMatrices::D3DTS_VIEW));
			debugEffect->SetProjection(gameInstance->GetTransformMatrix(CameraMatrices::D3DTS_PROJ));
			debugEffect->Apply(deviceContext.Get());
			deviceContext->IASetInputLayout(debugLayout.Get());
			const int edges[12][2] = { {0,1}, {1,2}, {2,3}, {3,0}, {4,5}, {5,6}, {6,7}, {7,4}, {0,4}, {1,5}, {2,6}, {3,7} };
			debugBatch->Begin();
			for (int i = 0; i < 2; ++i)
			{
				BoundingBox cube(cubePositions[i], _float3(0.06f, 0.06f, 0.06f));
				_float3 corners[8];
				cube.GetCorners(corners);
				_vector color = i == 0 ? XMVectorSet(0.f, 1.f, 0.f, 1.f) : XMVectorSet(1.f, 0.f, 1.f, 1.f);
				for (const auto& edge : edges)
					debugBatch->DrawLine(VertexPositionColor(XMLoadFloat3(&corners[edge[0]]), color), VertexPositionColor(XMLoadFloat3(&corners[edge[1]]), color));
			}
			debugBatch->End();
			deviceContext->OMSetDepthStencilState(previousDepth.Get(), reference);
		}
		void RenderImgui()
		{
			if (ImGui::BeginCombo("Animation", model->GetAnimationName(animationIndex).c_str()))
			{
				for (int i = 0; i < model->GetNumAnimations(); ++i)
				{
					if (model->GetAnimation(i)->IsUseless()) continue;
					ImGui::PushID(i);
					if (ImGui::Selectable(model->GetAnimationName(i).c_str(), animationIndex == i))
					{
						animationIndex = i;
						finished = false;
						Replay();
					}
					ImGui::PopID();
				}
				ImGui::EndCombo();
			}
			if (ImGui::Button("Replay original trail")) { trailBuffer->SetBezier(false); showTrail = true; animationIndex = attackIndex; finished = false; Replay(); }
			ImGui::SameLine();
			if (ImGui::Button(playing ? "Pause" : "Play")) playing = !playing;
			ImGui::SameLine();
			if (ImGui::Button("Replay")) { finished = false; Replay(); }
			ImGui::Checkbox("Loop", &loop);
			ImGui::SliderFloat("Playback speed", &speed, 0.1f, 1.5f, "%.2fx");
			float time = model->GetAnimation(animationIndex)->GetCurTimeSeconds();
			const float duration = model->GetAnimation(animationIndex)->GetDurationSeconds();
			if (ImGui::SliderFloat("Animation time", &time, 0.f, duration, "%.3f s", ImGuiSliderFlags_AlwaysClamp))
				SeekTime(time);
			if (animationIndex == attackIndex)
			{
				bool changed = ImGui::DragFloat("Trail start", &trailStartTime, 0.01f, 0.f, duration, "%.3f s", ImGuiSliderFlags_AlwaysClamp);
				changed |= ImGui::DragFloat("Trail end", &trailEndTime, 0.01f, 0.f, duration, "%.3f s", ImGuiSliderFlags_AlwaysClamp);
				if (ImGui::Button("Set start here")) { trailStartTime = time; changed = true; }
				ImGui::SameLine();
				if (ImGui::Button("Set end here")) { trailEndTime = time; changed = true; }
				if (changed)
				{
					trailStartTime = (max)(0.f, (min)(trailStartTime, duration));
					trailEndTime = (max)(trailStartTime, (min)(trailEndTime, duration));
					SeekTime(time);
				}
				ImGui::Text("Trail: %.3f - %.3f s | Animation: %.3f s", trailStartTime, trailEndTime, duration);
				ImGui::TextUnformatted("End hides the trail. Replay to preview the selected range.");
				ImGui::TextUnformatted("Preview only. Changing model resets the range.");
			}
			float lifetime = trailBuffer->GetLifeTime();
			if (ImGui::SliderFloat("Trail lifetime", &lifetime, 0.05f, 0.75f, "%.2f s", ImGuiSliderFlags_AlwaysClamp))
				trailBuffer->SetLifeTime(lifetime);
			if (ImGui::Button("Reset lifetime"))
				trailBuffer->SetLifeTime(defaultLifeTime);
			ImGui::SameLine();
			ImGui::Checkbox("Show trail", &showTrail);
			ImGui::Checkbox("Trail wireframe", &wireframeTrail);
			bool bezier = trailBuffer->IsBezier();
			if (ImGui::Checkbox("Bezier smoothing", &bezier))
				trailBuffer->SetBezier(bezier);
			const char* const names[] = {
				modelIndex == 0 ? "Game default (Trail02)" : "Game default (Trail01)",
				"Solid blue", "Original texture", "Wide white (trail_modular)",
				"Wide red (trail_red)", "Wide purple (trail_purple)", "Soft white (trail_15)"
			};
			static const wchar_t* const files[] = {
				L"../Bin/Resources/Textures/Effect/Trail/trail_modular.png",
				L"../Bin/Resources/Textures/Effect/Trail/trail_red.png",
				L"../Bin/Resources/Textures/PlayerEffect/1004/trail_purple.png",
				L"../Bin/Resources/Textures/PlayerEffect/ProjectileMove/trail_15.png"
			};
			static_assert(_countof(names) == _countof(files) + 3);
			int selectedTexture = textureIndex;
			if (ImGui::Combo("Trail texture", &selectedTexture, names, _countof(names)))
			{
				ComPtr<ID3D11ShaderResourceView> preview;
				textureLoadFailed = false;
				if (selectedTexture == 0)
					preview = GameTrailTexture();
				else if (selectedTexture == 1)
					preview = blueTrailTexture;
				else if (selectedTexture >= 3)
				{
					const HRESULT com = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
					textureLoadFailed = FAILED(DirectX::CreateWICTextureFromFile(device.Get(), files[selectedTexture - 3], nullptr, preview.GetAddressOf()));
					if (SUCCEEDED(com)) CoUninitialize();
				}
				if (!textureLoadFailed)
				{
					textureIndex = selectedTexture;
					trail->SetTrailTexture(preview.Get(), true);
				}
			}
			if (textureLoadFailed)
				ImGui::TextUnformatted("Texture load failed. Previous texture kept.");
			ImGui::Checkbox("Show attachment cubes", &showCubes);
			ImGui::Separator();
			ImGui::TextUnformatted("Trail attachment positions (local X / Y / Z)");
			_float3 high = trailBuffer->GetLocalHighPosition();
			_float3 low = trailBuffer->GetLocalLowPosition();
			bool positionsChanged = ImGui::DragFloat3("High (green)", &high.x, 0.05f, 0.f, 0.f, "%.2f");
			positionsChanged |= ImGui::DragFloat3("Low (magenta)", &low.x, 0.05f, 0.f, 0.f, "%.2f");
			if (ImGui::Button("Reset attachment positions"))
			{
				high = defaultHighPosition;
				low = defaultLowPosition;
				positionsChanged = true;
			}
			if (positionsChanged)
			{
				trailBuffer->SetLocalPositions(high, low);
				trailBuffer->ResetTrailBuffers();
				trailSamples = 0;
				UpdateSocket();
			}
			ImGui::TextUnformatted("Ctrl + click a value to type.");
			ImGui::Separator();
			ImGui::TextColored(ImVec4(0.f, 1.f, 0.f, 1.f), "Green: trail High");
			ImGui::TextColored(ImVec4(1.f, 0.f, 1.f, 1.f), "Magenta: trail Low");
			ImGui::TextUnformatted("Socket: Bip001 Prop1");
			ImGui::TextUnformatted("Cubes stay visible through the model.");
			ImGui::Text("Trail: %s | Animation index: %d", trail->IsActive() ? "Active" : "Inactive", animationIndex);
		}

	private:
		ID3D11ShaderResourceView* GameTrailTexture() const
		{
			auto* effects = EffectManager::GetInstance();
			return modelIndex == 0 ? effects->GetSwordTrailTexture() : effects->GetSpearTrailTexture();
		}

		Model*                          model = nullptr;
		Shader*                         shader = nullptr;
		VIBufferTrail*                  trailBuffer = nullptr;
		const _float4x4*                socket = nullptr;
		shared_ptr<EffectTrail>         trail;
		ComPtr<ID3D11ShaderResourceView> blueTrailTexture;
		int                             textureIndex = 0;
		bool                            textureLoadFailed = false;
		unique_ptr<PrimitiveBatch<VertexPositionColor>> debugBatch;
		unique_ptr<BasicEffect>          debugEffect;
		ComPtr<ID3D11InputLayout>        debugLayout;
		_float3                         cubePositions[2] = {};
		_float3                         defaultHighPosition = {};
		_float3                         defaultLowPosition = {};
		ComPtr<ID3D11DepthStencilState>  debugDepth;
		ComPtr<ID3D11DepthStencilState>  floorDepth;
		ComPtr<ID3D11RasterizerState>    floorRaster;
		int                             modelIndex = 0;
		int                             attackIndex = 13;
		int                             animationIndex = 13;
		int                             trailSamples = 0;
		float                           speed = 1.f;
		float                           defaultLifeTime = 0.f;
		bool                            playing = true;
		bool                            finished = false;
		bool                            loop = true;
		float                           trailStartTime = 0.f;
		float                           trailEndTime = 0.f;
		bool                            showTrail = true;
		bool                            wireframeTrail = false;
		bool                            showCubes = true;
	};

	LevelTrailTest::LevelTrailTest(ID3D11Device* device, ID3D11DeviceContext* context) : Level(device, context) {}

	HRESULT LevelTrailTest::Initialize()
	{
		if (FAILED(SelectModel(0))) return E_FAIL;
		savedView = gameInstance->GetTransformMatrixFloat4x4(CameraMatrices::D3DTS_VIEW);
		savedProjection = gameInstance->GetTransformMatrixFloat4x4(CameraMatrices::D3DTS_PROJ);
		const LIGHT_DESC* light = gameInstance->GetLightDesc(0);
		if (!light || light->eType != LIGHT_DESC::TYPE_DIRECTIONAL) return E_FAIL;
		savedLight = *light;
		savedState = true;
		gameInstance->SetLightColors(0, _float4(0.4f, 0.4f, 0.4f, 1.f), _float4(1.f, 1.f, 1.f, 1.f), _float4(0.1f, 0.1f, 0.1f, 1.f));
		return S_OK;
	}

	HRESULT LevelTrailTest::SelectModel(int index)
	{
		auto next = make_shared<TrailTestModel>(device.Get(), deviceContext.Get());
		if (FAILED(next->Initialize(&index))) return E_FAIL;
		model = next;
		modelIndex = index;
		return S_OK;
	}

	void LevelTrailTest::Update(const _float& deltaTime)
	{
		frameDeltaTime = deltaTime;
		model->Update(deltaTime);
	}

	void LevelTrailTest::UpdateCamera()
	{
		const ImGuiIO& io = ImGui::GetIO();
		const ImGuiViewport* viewport = ImGui::GetMainViewport();
		const bool insideView = io.MousePos.x >= viewport->Pos.x && io.MousePos.y >= viewport->Pos.y && io.MousePos.x < viewport->Pos.x + viewport->Size.x && io.MousePos.y < viewport->Pos.y + viewport->Size.y;
		const bool cameraInput = GetForegroundWindow() == g_hWnd && insideView && !io.WantCaptureMouse;
		const bool rotating = cameraInput && ImGui::IsMouseDown(ImGuiMouseButton_Right);
		if (rotating && rotatingCamera)
		{
			cameraYaw += io.MouseDelta.x * 0.2f;
			cameraPitch -= io.MouseDelta.y * 0.2f;
			cameraPitch = max(-89.f, min(89.f, cameraPitch));
		}
		rotatingCamera = rotating;
		const float yaw = XMConvertToRadians(cameraYaw);
		const float pitch = XMConvertToRadians(cameraPitch);
		_vector forward = XMVectorSet(sinf(yaw) * cosf(pitch), sinf(pitch), cosf(yaw) * cosf(pitch), 0.f);
		_vector right = XMVectorSet(cosf(yaw), 0.f, -sinf(yaw), 0.f);
		_vector position = XMLoadFloat3(&cameraPosition);
		if (cameraInput)
		{
			position += forward * io.MouseWheel * 0.8f;
			if (!io.WantCaptureKeyboard)
			{
				_vector movement = XMVectorZero();
				if (GetAsyncKeyState('W') & 0x8000) movement += forward;
				if (GetAsyncKeyState('S') & 0x8000) movement -= forward;
				if (GetAsyncKeyState('D') & 0x8000) movement += right;
				if (GetAsyncKeyState('A') & 0x8000) movement -= right;
				if (GetAsyncKeyState('E') & 0x8000) movement += XMVectorSet(0.f, 1.f, 0.f, 0.f);
				if (GetAsyncKeyState('Q') & 0x8000) movement -= XMVectorSet(0.f, 1.f, 0.f, 0.f);
				if (!XMVector3Equal(movement, XMVectorZero())) position += XMVector3Normalize(movement) * 4.f * frameDeltaTime;
			}
		}
		XMStoreFloat3(&cameraPosition, position);
		gameInstance->SetTransformMatrix(CameraMatrices::D3DTS_VIEW, XMMatrixLookToLH(position, forward, XMVectorSet(0.f, 1.f, 0.f, 0.f)));
		gameInstance->SetTransformMatrix(CameraMatrices::D3DTS_PROJ, XMMatrixPerspectiveFovLH(XMConvertToRadians(static_cast<float>(cameraFovDegrees)), float(g_iWinSizeX) / g_iWinSizeY, 0.1f, 150.f));
		gameInstance->UpdateCameraMatrices();
	}

	void LevelTrailTest::RenderFloor()
	{
		model->DrawFloor();
	}

	HRESULT LevelTrailTest::Render()
	{
		if (FAILED(model->DrawTrailWireframe())) return E_FAIL;
		model->DrawCubes();
		return S_OK;
	}

	void LevelTrailTest::RenderImgui()
	{
		if (ImGui::Button("Return to game")) closeRequested = true;
		int selected = modelIndex;
		if (ImGui::Combo("Model", &selected, "Sword soldier (Monster01)\0Red spear soldier (Monster02)\0"))
		{
			if (FAILED(SelectModel(selected))) SHOW_ERROR_MESSAGE("Failed to load trail test model");
		}
		model->RenderImgui();
		ImGui::Separator();
		ImGui::TextUnformatted("RMB: Look | Wheel: Move | WASD: Move | Q/E: Down/Up");
		ImGui::Text("FOV: %d deg | Ctrl +/-: Zoom | Ctrl 0: Reset", cameraFovDegrees);
	}

	LevelTrailTest::~LevelTrailTest()
	{
		if (!savedState) return;
		gameInstance->SetTransformMatrix(CameraMatrices::D3DTS_VIEW, XMLoadFloat4x4(&savedView));
		gameInstance->SetTransformMatrix(CameraMatrices::D3DTS_PROJ, XMLoadFloat4x4(&savedProjection));
		gameInstance->UpdateCameraMatrices();
		gameInstance->SetLightColors(0, savedLight.vAmbient, savedLight.vDiffuse, savedLight.vSpecular);
	}
}
#endif
