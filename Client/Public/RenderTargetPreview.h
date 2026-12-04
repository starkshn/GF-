#pragma once
#ifdef _DEBUG
#include <d3d11.h>
#include <wrl/client.h>
using Microsoft::WRL::ComPtr;
struct ImDrawList;
struct ImDrawCmd;
namespace Engine { class GameInstance; }

class RenderTargetPreview
{
public:
    ~RenderTargetPreview();
    HRESULT Initialize(ID3D11Device* device, ID3D11DeviceContext* context);
    void Draw(Engine::GameInstance* gameInstance, bool* open);

private:
    static void BindPreviewShader(const ImDrawList* list, const ImDrawCmd* command);
    void DrawImage(ID3D11ShaderResourceView* view, float width, float height, int mode);
    ComPtr<ID3D11DeviceContext> context;
    ComPtr<ID3D11PixelShader> pixelShader;
    float tileWidth = 240.f;
};
#endif
