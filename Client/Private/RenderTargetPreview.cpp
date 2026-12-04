#include "pch.h"
#ifdef _DEBUG
#include "RenderTargetPreview.h"
#include "GameInstance.h"
#include "RenderResourceNames.h"
#include "imgui.h"
#include <d3dcompiler.h>
#pragma comment(lib, "d3dcompiler.lib")

RenderTargetPreview::~RenderTargetPreview()
{
    if (pixelShader)
        pixelShader->Release();
}

HRESULT RenderTargetPreview::Initialize(ID3D11Device* device, ID3D11DeviceContext* deviceContext)
{
    context = deviceContext;
    ID3DBlob* code = nullptr;
    ID3DBlob* errors = nullptr;
    HRESULT result = D3DCompileFromFile(L"../Bin/ShaderFiles/DebugTexturePreview.hlsl", nullptr, D3D_COMPILE_STANDARD_FILE_INCLUDE, "PS_MAIN", "ps_5_0", D3DCOMPILE_ENABLE_STRICTNESS, 0, &code, &errors);
    if (errors)
    {
        OutputDebugStringA(static_cast<const char*>(errors->GetBufferPointer()));
        errors->Release();
    }
    if (FAILED(result))
        return result;
    result = device->CreatePixelShader(code->GetBufferPointer(), code->GetBufferSize(), nullptr, &pixelShader);
    code->Release();
    return result;
}

void RenderTargetPreview::BindPreviewShader(const ImDrawList*, const ImDrawCmd* command)
{
    auto* preview = static_cast<RenderTargetPreview*>(command->UserCallbackData);
    preview->context->PSSetShader(preview->pixelShader, nullptr, 0);
}

void RenderTargetPreview::DrawImage(ID3D11ShaderResourceView* view, float width, float height, int mode)
{
    ImDrawList* drawList = ImGui::GetWindowDrawList();
    drawList->AddCallback(BindPreviewShader, this);
    ImGui::Image(reinterpret_cast<ImTextureID>(view), ImVec2(width, height), ImVec2(0, 0), ImVec2(1, 1), ImVec4(mode / 3.f, 1, 1, 1));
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
        int mode;
        int condition;
    };
    // Order follows Renderer::RenderFrame. These are borrowed views.
    static const Target targets[] = {
        { "1. Shadow", "Light depth", Engine::RenderTextureNames::ShadowDepth, "Light-view depth | black: near, white: 50+ units", 1, 0 },
        { "2. Surface data", "BaseObject color", Engine::RenderTextureNames::Diffuse, "Material color before lighting", 0, 0 },
        { "2. Surface data", "Normals", Engine::RenderTextureNames::Normal, "Encoded surface normal RGB", 0, 0 },
        { "2. Surface data", "Camera depth", Engine::RenderTextureNames::SceneDepth, "Green channel | black: near, white: 50+ units", 2, 0 },
        { "2. Surface data", "World position", Engine::RenderTextureNames::WorldPosition, "Position visualized as repeating XYZ colors", 3, 0 },
        { "2. Surface data", "Outline mask", Engine::RenderTextureNames::OutlineMask, "Input mask for the outline pass", 0, 0 },
        { "3. Lighting", "Diffuse light", Engine::RenderTextureNames::DiffuseLight, "Light contribution before combining with base color", 0, 0 },
        { "3. Lighting", "Specular light", Engine::RenderTextureNames::SpecularLight, "Specular contribution", 0, 0 },
        { "4. Outline", "Outline result", Engine::RenderTextureNames::Outline, "Outline objects and detected edges", 0, 0 },
        { "5. Glow", "Source", Engine::RenderTextureNames::GlowSource, "Glow objects before blur", 0, 0 },
        { "5. Glow", "Downsample", Engine::RenderTextureNames::GlowDownsample, "Source reduced to half width and height", 0, 1 },
        { "5. Glow", "Horizontal blur", Engine::RenderTextureNames::GlowBlurHorizontal, "Downsample -> horizontal blur", 0, 1 },
        { "5. Glow", "Vertical blur", Engine::RenderTextureNames::GlowBlurVertical, "Horizontal blur -> vertical blur", 0, 1 },
        { "5. Glow", "Result", Engine::RenderTextureNames::GlowResult, "Upsampled glow used by scene composition", 0, 1 },
        { "6. Distortion", "Distortion data", Engine::RenderTextureNames::Distortion, "Distortion input for scene composition", 0, 2 },
        { "7. Scene blur", "Combined scene", Engine::RenderTextureNames::SceneColor, "Intermediate scene only when scene blur is active", 0, 3 },
        { "7. Scene blur", "Horizontal blur", Engine::RenderTextureNames::SceneBlurHorizontal, "Vertical blur writes directly to the screen", 0, 3 }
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
            const float width = (std::min)(tileWidth, (std::max)(100.f, available - 16.f));
            const float spacing = ImGui::GetStyle().ItemSpacing.x;
            const int columns = (std::max)(1, static_cast<int>((available + spacing) / (width + 16.f + spacing)));
            for (int i = first; i < end; ++i)
            {
                const Target& target = targets[i];
                if ((i - first) % columns != 0)
                    ImGui::SameLine();
                ImGui::PushID(i);
                const float height = width * 9.f / 16.f;
                ImGui::BeginChild("tile", ImVec2(width + 16.f, height + 68.f), true, ImGuiWindowFlags_NoScrollbar);
                ImGui::TextUnformatted(target.title);
                const bool active = target.condition == 0 || (target.condition == 1 && glow) || (target.condition == 2 && distortion) || (target.condition == 3 && sceneBlur);
                ID3D11ShaderResourceView* view = active ? gameInstance->GetRenderTargetShaderResourceView(target.name) : nullptr;
                if (view)
                {
                    ID3D11Resource* resource = nullptr;
                    ID3D11Texture2D* texture = nullptr;
                    D3D11_TEXTURE2D_DESC desc = {};
                    view->GetResource(&resource);
                    if (resource && SUCCEEDED(resource->QueryInterface(__uuidof(ID3D11Texture2D), reinterpret_cast<void**>(&texture))))
                    {
                        texture->GetDesc(&desc);
                        texture->Release();
                    }
                    if (resource)
                        resource->Release();
                    const float aspect = desc.Width ? static_cast<float>(desc.Height) / desc.Width : 9.f / 16.f;
                    const float imageHeight = (std::min)(height, width * aspect);
                    DrawImage(view, imageHeight / aspect, imageHeight, target.mode);
                    if (ImGui::IsItemHovered())
                    {
                        ImGui::BeginTooltip();
                        ImGui::TextUnformatted(target.title);
                        ImGui::TextUnformatted(target.description);
                        const float largeWidth = (std::min)(600.f, (std::min)(display.x * 0.65f, display.y * 0.65f / aspect));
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
