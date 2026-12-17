#pragma once
#ifdef _DEBUG
#include <d3d11.h>
#include <DirectXTK/SpriteBatch.h>
#include <wrl/client.h>
using Microsoft::WRL::ComPtr;
struct ImDrawList;
struct ImDrawCmd;
namespace Engine
{
	class GameInstance;
}

class RenderTargetPreview
{
public:
	~RenderTargetPreview();
	HRESULT						Initialize(ID3D11Device* device, ID3D11DeviceContext* context);
	void						Draw(Engine::GameInstance* gameInstance);

	void						DrawOutlineStrip(Engine::GameInstance* gameInstance, bool outlineOnly, int sizePercent);
private:
	std::unique_ptr<DirectX::SpriteBatch> stripBatch;
	enum class PreviewMode { Color, LightDepth, CameraDepth, WorldPosition, Edge, Count };
	enum class PreviewPass { Always, Glow, Distortion, SceneBlur };
	struct PreviewShader
	{
		ID3D11DeviceContext*		context = nullptr;
		ComPtr<ID3D11PixelShader>	shader;
	};
	static void					BindPreviewShader(const ImDrawList* list, const ImDrawCmd* command);
	void						DrawImage(ID3D11ShaderResourceView* view, float width, float height, PreviewMode mode);
	ComPtr<ID3D11DeviceContext>	context;
	PreviewShader				previewShaders[static_cast<int>(PreviewMode::Count)];
	ComPtr<ID3D11PixelShader> stripShaders[static_cast<int>(PreviewMode::Count)];
	float						tileWidth = 240.f;
};
#endif
