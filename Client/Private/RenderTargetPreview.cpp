#include "pch.h"
#ifdef _DEBUG
#include "RenderTargetPreview.h"
#include "GameInstance.h"
#include "RenderResourceNames.h"
#include "imgui.h"
#include <d3dcompiler.h>
#pragma comment(lib, "d3dcompiler.lib")

RenderTargetPreview::~RenderTargetPreview() = default;

HRESULT RenderTargetPreview::Initialize(ID3D11Device* device, ID3D11DeviceContext* deviceContext)
{
    context = deviceContext;
    const char* modeNames[] = { "PREVIEW_COLOR", "PREVIEW_LIGHT_DEPTH", "PREVIEW_CAMERA_DEPTH", "PREVIEW_WORLD_POSITION" };
    for (int i = 0; i < static_cast<int>(PreviewMode::Count); ++i)
    {
        D3D_SHADER_MACRO defines[] = { { modeNames[i], "1" }, { nullptr, nullptr } };
        ComPtr<ID3DBlob> code;
        ComPtr<ID3DBlob> errors;
        HRESULT result = D3DCompileFromFile(L"../Bin/ShaderFiles/DebugTexturePreview.hlsl", defines, D3D_COMPILE_STANDARD_FILE_INCLUDE, "PS_MAIN", "ps_5_0", D3DCOMPILE_ENABLE_STRICTNESS, 0, &code, &errors);
        if (errors)
            OutputDebugStringA(static_cast<const char*>(errors->GetBufferPointer()));
        if (FAILED(result))
            return result;
        previewShaders[i].context = context.Get();
        result = device->CreatePixelShader(code->GetBufferPointer(), code->GetBufferSize(), nullptr, &previewShaders[i].shader);
        if (FAILED(result))
            return result;
    }
    return S_OK;
}

void RenderTargetPreview::BindPreviewShader(const ImDrawList*, const ImDrawCmd* command)
{
    auto* preview = static_cast<PreviewShader*>(command->UserCallbackData);
    preview->context->PSSetShader(preview->shader.Get(), nullptr, 0);
}

void RenderTargetPreview::DrawImage(ID3D11ShaderResourceView* view, float width, float height, PreviewMode mode)
{
    ImDrawList* drawList = ImGui::GetWindowDrawList();
    drawList->AddCallback(BindPreviewShader, &previewShaders[static_cast<int>(mode)]);
    ImGui::Image(reinterpret_cast<ImTextureID>(view), ImVec2(width, height), ImVec2(0, 0), ImVec2(1, 1));
    drawList->AddCallback(ImDrawCallback_ResetRenderState, nullptr);
}

void RenderTargetPreview::Draw(Engine::GameInstance* gameInstance, bool* open)
{
    if (!*open)
        return;
    struct Target
    {
        const char* stage;
        const char* title;
        const wchar_t* name;
        const char* description;
        PreviewMode mode;
        PreviewPass pass;
    };
    // Order follows Renderer::RenderFrame. These are borrowed views.
    static const Target targets[] = {
        { "1. Shadow", "Light depth", Engine::RenderTextureNames::ShadowDepth, "Light-view depth | black: near, white: 50+ units", PreviewMode::LightDepth, PreviewPass::Always },
        { "2. Surface data", "Base color", Engine::RenderTextureNames::Diffuse, "Material color before lighting", PreviewMode::Color, PreviewPass::Always },
        { "2. Surface data", "Normals", Engine::RenderTextureNames::Normal, "Encoded surface normal RGB", PreviewMode::Color, PreviewPass::Always },
        { "2. Surface data", "Camera depth", Engine::RenderTextureNames::SceneDepth, "Green channel | black: near, white: 50+ units", PreviewMode::CameraDepth, PreviewPass::Always },
        { "2. Surface data", "World position", Engine::RenderTextureNames::WorldPosition, "Position visualized as repeating XYZ colors", PreviewMode::WorldPosition, PreviewPass::Always },
        { "2. Surface data", "Outline mask", Engine::RenderTextureNames::OutlineMask, "Input mask for the outline pass", PreviewMode::Color, PreviewPass::Always },
        { "3. Lighting", "Diffuse light", Engine::RenderTextureNames::DiffuseLight, "Light contribution before combining with base color", PreviewMode::Color, PreviewPass::Always },
        { "3. Lighting", "Specular light", Engine::RenderTextureNames::SpecularLight, "Specular contribution", PreviewMode::Color, PreviewPass::Always },
        { "4. Outline", "Outline result", Engine::RenderTextureNames::Outline, "Outline objects and detected edges", PreviewMode::Color, PreviewPass::Always },
        { "5. Glow", "Source", Engine::RenderTextureNames::GlowSource, "Glow objects before blur", PreviewMode::Color, PreviewPass::Always },
        { "5. Glow", "Downsample", Engine::RenderTextureNames::GlowDownsample, "Source reduced to half width and height", PreviewMode::Color, PreviewPass::Glow },
        { "5. Glow", "Horizontal blur", Engine::RenderTextureNames::GlowBlurHorizontal, "Downsample -> horizontal blur", PreviewMode::Color, PreviewPass::Glow },
        { "5. Glow", "Vertical blur", Engine::RenderTextureNames::GlowBlurVertical, "Horizontal blur -> vertical blur", PreviewMode::Color, PreviewPass::Glow },
        { "5. Glow", "Result", Engine::RenderTextureNames::GlowResult, "Upsampled glow used by scene composition", PreviewMode::Color, PreviewPass::Glow },
        { "6. Distortion", "Distortion data", Engine::RenderTextureNames::Distortion, "Distortion input for scene composition", PreviewMode::Color, PreviewPass::Distortion },
        { "7. Scene blur", "Combined scene", Engine::RenderTextureNames::SceneColor, "Intermediate scene only when scene blur is active", PreviewMode::Color, PreviewPass::SceneBlur },
        { "7. Scene blur", "Horizontal blur", Engine::RenderTextureNames::SceneBlurHorizontal, "Vertical blur writes directly to the screen", PreviewMode::Color, PreviewPass::SceneBlur }
    };
    const ImVec2 display = ImGui::GetIO().DisplaySize;
    const float availableWidth = display.x > 700.f ? display.x - 320.f : display.x - 24.f;
    const ImGuiViewport* mainViewport = ImGui::GetMainViewport();
    ImGui::SetNextWindowPos(ImVec2(mainViewport->WorkPos.x + 12.f, mainViewport->WorkPos.y + 12.f), ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowSize(ImVec2(availableWidth, display.y - 24.f), ImGuiCond_FirstUseEver);
    ImGui::SetNextWindowSizeConstraints(ImVec2(300, 220), ImVec2(FLT_MAX, FLT_MAX));
    if (!ImGui::Begin("Render passes", open))
    {
        ImGui::End();
        return;
    }
    ImGui::TextUnformatted("Tab: mouse | Drag title outside game | Hover: enlarge");
    ImGui::SliderFloat("Preview width", &tileWidth, 160.f, 400.f, "%.0f px");
    ImGui::TextDisabled("Preview only. Final scene stays in the game viewport.");
    const bool glow = gameInstance->IsGlowEnabled();
    const bool distortion = gameInstance->IsDistortionEnabled();
    const bool sceneBlur = gameInstance->IsSceneBlurEnabled();
    const int count = sizeof(targets) / sizeof(targets[0]);
    for (int first = 0; first < count;)
    {
        int end = first + 1;
        while (end < count && strcmp(targets[first].stage, targets[end].stage) == 0)
            ++end;
        if (ImGui::CollapsingHeader(targets[first].stage, ImGuiTreeNodeFlags_DefaultOpen))
        {
            const float available = ImGui::GetContentRegionAvail().x;
            const float width = (min)(tileWidth, (max)(100.f, available - 16.f));
            const float spacing = ImGui::GetStyle().ItemSpacing.x;
            const int columns = (max)(1, static_cast<int>((available + spacing) / (width + 16.f + spacing)));
            for (int i = first; i < end; ++i)
            {
                const Target& target = targets[i];
                if ((i - first) % columns != 0)
                    ImGui::SameLine();
                ImGui::PushID(i);
                const float height = width * 9.f / 16.f;
                ImGui::BeginChild("tile", ImVec2(width + 16.f, height + 68.f), true, ImGuiWindowFlags_NoScrollbar);
                ImGui::TextUnformatted(target.title);
                bool active = true;
                switch (target.pass)
                {
                case PreviewPass::Glow: active = glow; break;
                case PreviewPass::Distortion: active = distortion; break;
                case PreviewPass::SceneBlur: active = sceneBlur; break;
                case PreviewPass::Always: break;
                }
                ID3D11ShaderResourceView* view = active ? gameInstance->GetRenderTargetShaderResourceView(target.name) : nullptr;
                if (view)
                {
                    ComPtr<ID3D11Resource> resource;
                    ComPtr<ID3D11Texture2D> texture;
                    D3D11_TEXTURE2D_DESC desc = {};
                    view->GetResource(&resource);
                    if (resource && SUCCEEDED(resource.As(&texture)))
                    {
                        texture->GetDesc(&desc);
                        ResetRef(texture);
                    }
                    if (resource.Get())
                        ResetRef(resource);
                    const float aspect = desc.Width ? static_cast<float>(desc.Height) / desc.Width : 9.f / 16.f;
                    const float imageHeight = (min)(height, width * aspect);
                    DrawImage(view, imageHeight / aspect, imageHeight, target.mode);
                    if (ImGui::IsItemHovered())
                    {
                        ImGui::BeginTooltip();
                        ImGui::TextUnformatted(target.title);
                        ImGui::TextUnformatted(target.description);
                        const float largeWidth = (min)(600.f, (min)(display.x * 0.65f, display.y * 0.65f / aspect));
                        DrawImage(view, largeWidth, largeWidth * aspect, target.mode);
                        ImGui::EndTooltip();
                    }
                    ImGui::TextDisabled("%u x %u", desc.Width, desc.Height);
                }
                else
                {
                    ImGui::TextDisabled(active ? "Texture unavailable" : "OFF - not updated");
                    ImGui::Dummy(ImVec2(width, height - 20.f));
                }
                ImGui::EndChild();
                ImGui::PopID();
            }
        }
        first = end;
    }
    ImGui::End();
}
#endif
