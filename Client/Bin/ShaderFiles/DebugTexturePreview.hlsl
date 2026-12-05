Texture2D previewTexture : register(t0);
SamplerState previewSampler : register(s0);

struct PS_INPUT
{
    float4 position : SV_POSITION;
    float4 color : COLOR0;
    float2 uv : TEXCOORD0;
};

float4 PS_MAIN(PS_INPUT input) : SV_TARGET
{
    float4 value = previewTexture.Sample(previewSampler, input.uv);
#if defined(PREVIEW_LIGHT_DEPTH)
    return float4(saturate(value.xxx * 20.0f), 1.0f);
#elif defined(PREVIEW_CAMERA_DEPTH)
    return float4(saturate(value.yyy * 20.0f), 1.0f);
#elif defined(PREVIEW_WORLD_POSITION)
    return float4(frac(abs(value.xyz) * 0.05f), 1.0f);
#else
    return float4(saturate(value.rgb), 1.0f);
#endif
}
