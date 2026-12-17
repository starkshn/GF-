Texture2D previewTexture : register(t0);
SamplerState previewSampler : register(s0);

struct PS_INPUT
{
    float4 position : SV_POSITION;
// Match the output register order of each vertex shader.
#ifdef PREVIEW_SPRITE
    float2 uv : TEXCOORD0;
    float4 color : COLOR0;
#else
    float4 color : COLOR0;
    float2 uv : TEXCOORD0;
#endif
};

float4 PS_MAIN(PS_INPUT input) : SV_TARGET
{
    float4 value = previewTexture.Sample(previewSampler, input.uv);
#if defined(PREVIEW_EDGE)
    // Keep one-pixel edges visible when reducing the outline to the preview size.
    float2 pixel = float2(ddx(input.uv.x), ddy(input.uv.y)) * 0.2f;
    float edge = 0.0f;
    [unroll] for (int y = -2; y <= 2; y += 2)
        [unroll] for (int x = -2; x <= 2; x += 2)
            edge = max(edge, previewTexture.SampleLevel(previewSampler, input.uv + pixel * float2(x, y), 0).r);
    return float4(saturate(edge * 4.0f), 0.0f, 0.0f, 1.0f);
#elif defined(PREVIEW_LIGHT_DEPTH)
    return float4(saturate(value.xxx * 20.0f), 1.0f);
#elif defined(PREVIEW_CAMERA_DEPTH)
    return float4(saturate(value.yyy * 20.0f), 1.0f);
#elif defined(PREVIEW_WORLD_POSITION)
    return float4(frac(abs(value.xyz) * 0.05f), 1.0f);
#else
    return float4(saturate(value.rgb), 1.0f);
#endif
}
