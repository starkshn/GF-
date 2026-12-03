#pragma once
#ifdef _DEBUG
#include <d3d11.h>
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
    ID3D11DeviceContext* context = nullptr;
    ID3D11PixelShader* pixelShader = nullptr;
    float tileWidth = 240.f;
};
#endif
