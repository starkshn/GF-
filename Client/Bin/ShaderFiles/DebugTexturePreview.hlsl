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
    // The ImGui vertex color selects the visualization, not the scene material.
    int mode = (int)round(input.color.r * 3.0f);
    if (mode == 1)
        return float4(saturate(value.xxx * 20.0f), 1.0f);
    if (mode == 2)
        return float4(saturate(value.yyy * 20.0f), 1.0f);
    if (mode == 3)
        return float4(frac(abs(value.xyz) * 0.05f), 1.0f);
    return float4(saturate(value.rgb), 1.0f);
}
