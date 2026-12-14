#pragma once

namespace Engine
{
	enum class DebugLinesPass : unsigned int
	{
		Default = 0,
	};

	enum class DeferredRenderingPass : unsigned int
	{
		DebugTexture = 0,
		DirectionalLight = 1,
		PointLight = 2,
		CombineScene = 3,
		SceneBlurHorizontal = 4,
		SceneBlurVertical = 5,
		OutlineEdges = 6,
		GlowTexture = 7,
		GlowDownsample = 8,
		GlowBlurHorizontal = 9,
		GlowBlurVertical = 10,
		GlowUpsample = 11,
		AddGlowToScene = 12,
	};

	enum class ImpactParticlesPass : unsigned int
	{
		Loop = 0,
		Once = 1,
	};

	enum class ImpactQuadsPass : unsigned int
	{
		Loop = 0,
		Once = 1,
	};

	enum class InstancedParticlesPass : unsigned int
	{
		Loop = 0,
		Once = 1,
		Dust = 2,
		Hit = 3,
		Shockwave = 4,
		Impact = 5,
		ImpactDust = 6,
		ImpactDustLight = 7,
		LightningDust = 8,
		Trail = 9,
	};

	enum class InstancedQuadsPass : unsigned int
	{
		Textured = 0,
	};

	enum class LoadingBarPass : unsigned int
	{
		Default = 0,
	};

	enum class MuzzleParticlesPass : unsigned int
	{
		Loop = 0,
		Once = 1,
	};

	enum class NavigationCellsPass : unsigned int
	{
		Default = 0,
	};

	enum class SkinnedMeshPass : unsigned int
	{
		GBuffer = 0,
		GBufferWithoutPicking = 1,
		ShadowDepth = 2,
		Dissolve = 3,
		SolidRedMask = 4,
		GBufferWithOutlineMask = 5,
	};

	enum class SkyboxPass : unsigned int
	{
		Cubemap = 0,
	};

	enum class SpawnParticlesPass : unsigned int
	{
		Loop = 0,
		Once = 1,
	};

	enum class SpriteEffectsPass : unsigned int
	{
		Textured = 0,
		SoftIntersection = 1,
		ImpactLateFade = 2,
		ImpactFade = 3,
		ImpactFlipbook = 4,
		ImpactSpot = 5,
		Projectile = 6,
		TrailFade = 7,
		WarningBright = 8,
		WarningDim = 9,
		Lightning = 10,
		NoiseRing = 11,
		FlameImpact = 12,
		FlameFlipbook = 13,
		Flame = 14,
		MuzzleFlipbook = 15,
		ImpactFlipbook4x4 = 16,
		ImpactFlipbook2x2 = 17,
		Muzzle = 18,
		NoiseFlame = 19,
		Portal = 20,
	};

	enum class StaticMeshPass : unsigned int
	{
		GBuffer = 0,
		AlphaThreshold = 1,
		NoiseSphere = 2,
	};

	enum class SurfaceImpactParticlesPass : unsigned int
	{
		Loop = 0,
		Once = 1,
	};

	enum class TerrainPass : unsigned int
	{
		Textured = 0,
		TexturedAlternate = 1,
	};

	enum class TerrainBrushPass : unsigned int
	{
		Textured = 0,
		Height = 1,
	};

	enum class TexturedCubePass : unsigned int
	{
		Textured = 0,
		TexturedAlternate = 1,
	};

	enum class TexturedSurfacePass : unsigned int
	{
		Textured = 0,
		TexturedAlternate = 1,
	};

	enum class TimedTrailPass : unsigned int
	{
		Default = 0,
		Wireframe = 1,
		AlphaOnly = 2,
	};

	enum class UIPass : unsigned int
	{
		Textured = 0,
		Background = 1,
		BarBackground = 2,
		FontColor = 3,
		HorizontalFill = 4,
		TextureAlpha = 5,
		DashOverlay = 6,
		AlphaFade = 7,
		Flipbook = 8,
		DamageNumber = 9,
		VerticalFill = 10,
	};

	enum class VertexColorPass : unsigned int
	{
		Default = 0,
	};

}
