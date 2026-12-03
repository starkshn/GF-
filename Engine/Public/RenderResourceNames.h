#pragma once

namespace Engine
{
namespace RenderTextureNames
{
    constexpr const wchar_t* DiffuseLight = L"DiffuseLightTexture";
    constexpr const wchar_t* Diffuse = L"DiffuseTexture";
    constexpr const wchar_t* Distortion = L"DistortionTexture";
    constexpr const wchar_t* GlowBlurHorizontal = L"GlowBlurHorizontalTexture";
    constexpr const wchar_t* GlowBlurVertical = L"GlowBlurVerticalTexture";
    constexpr const wchar_t* GlowDownsample = L"GlowDownsampleTexture";
    constexpr const wchar_t* GlowResult = L"GlowResultTexture";
    constexpr const wchar_t* GlowSource = L"GlowSourceTexture";
    constexpr const wchar_t* Normal = L"NormalTexture";
    constexpr const wchar_t* OutlineMask = L"OutlineMaskTexture";
    constexpr const wchar_t* Outline = L"OutlineTexture";
    constexpr const wchar_t* SceneBlurHorizontal = L"SceneBlurHorizontalTexture";
    constexpr const wchar_t* SceneColor = L"SceneColorTexture";
    constexpr const wchar_t* SceneDepth = L"SceneDepthTexture";
    constexpr const wchar_t* ShadowDepth = L"ShadowDepthTexture";
    constexpr const wchar_t* SpecularLight = L"SpecularLightTexture";
    constexpr const wchar_t* WorldPosition = L"WorldPositionTexture";
}
namespace RenderTargetGroupNames
{
    constexpr const wchar_t* Distortion = L"DistortionTargets";
    constexpr const wchar_t* GlowDownsample = L"GlowDownsampleTargets";
    constexpr const wchar_t* GlowHorizontal = L"GlowHorizontalTargets";
    constexpr const wchar_t* GlowResult = L"GlowResultTargets";
    constexpr const wchar_t* GlowSource = L"GlowSourceTargets";
    constexpr const wchar_t* GlowVertical = L"GlowVerticalTargets";
    constexpr const wchar_t* Lighting = L"LightingTargets";
    constexpr const wchar_t* Outline = L"OutlineTargets";
    constexpr const wchar_t* SceneBlurHorizontal = L"SceneBlurHorizontalTargets";
    constexpr const wchar_t* SceneColor = L"SceneColorTargets";
    constexpr const wchar_t* Shadow = L"ShadowTargets";
    constexpr const wchar_t* SurfaceData = L"SurfaceDataTargets";
}
}
