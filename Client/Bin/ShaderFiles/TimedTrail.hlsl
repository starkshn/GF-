
#include "../../../EngineSDK/hlsl/EngineShaderDefine.hlsli"

float4x4 g_WorldMatrix, g_ViewMatrix, g_ProjMatrix;
Texture2D g_Texture;
float g_MaxLifeTime;
float g_CurLifeTime;
Texture2D g_SceneDepthTexture;


struct VS_IN
{
    float3 vPosition : POSITION;
    float2 vTexcoord : TEXCOORD0; 
    float2 vLifeTime : TEXCOORD1;
};

struct VS_OUT
{
    float4 vPosition : SV_POSITION;
    float2 vTexcoord : TEXCOORD0;
    float2 vLifeTime : TEXCOORD1;
};


VS_OUT VS_MAIN(VS_IN In)
{
    VS_OUT Out = (VS_OUT)0;
    
    matrix matWV, matWVP;
    
    matWV = mul(g_WorldMatrix, g_ViewMatrix);
    matWVP = mul(matWV, g_ProjMatrix);
    
    Out.vPosition = mul(float4(In.vPosition, 1.f), matWVP);
    Out.vTexcoord = In.vTexcoord;
    Out.vLifeTime = In.vLifeTime;
    
    return Out;
}

struct PS_IN
{
    float4 vPosition : SV_POSITION;
    float2 vTexcoord : TEXCOORD0;
    float2 vLifeTime : TEXCOORD1;
};

struct PS_OUT
{
    float4 vColor : SV_TARGET0;
};

DepthStencilState DSSTrailReadOnly
{
    DepthEnable = true;
    DepthWriteMask = zero;
    DepthFunc = less_equal;
};

PS_OUT PS_TRAIL_ALPHA(PS_IN In)
{
    PS_OUT Out = (PS_OUT)0;
    Out.vColor = g_Texture.Sample(LinearSampler, In.vTexcoord);
    Out.vColor.a *= saturate(1.f - In.vLifeTime.y / In.vLifeTime.x);
    return Out;
}

PS_OUT PS_MAIN(PS_IN In)
{
    PS_OUT Out = (PS_OUT) 0;
    Out.vColor = g_Texture.Sample(LinearSampler, In.vTexcoord);
    
    if (Out.vColor.a < 0.1f)
        discard;
    
    float fAlpha = saturate(1.f - (In.vLifeTime.y / In.vLifeTime.x));
    Out.vColor.a *= fAlpha;
    
    return Out;
}


RasterizerState RSTrailWireframe
{
    FillMode = Wireframe;
    CullMode = None;
    DepthClipEnable = true;
};

PS_OUT PS_MAIN_WIREFRAME(PS_IN In)
{
    PS_OUT Out = (PS_OUT)0;
    if (In.vLifeTime.y >= In.vLifeTime.x)
        discard;
    Out.vColor = float4(0.f, 0.6f, 1.f, 1.f);
    return Out;
}

technique11 DefaultTechnique
{
    pass Default
    {
        SetRasterizerState(RSCullNone);
        SetDepthStencilState(DSSDefault, 0);
        SetBlendState(BSAlphaBlend, float4(0.f, 0.f, 0.f, 0.f), 0xffffffff);

        VertexShader = compile vs_5_0 VS_MAIN();
        GeometryShader = NULL;
        PixelShader = compile ps_5_0 PS_MAIN();
    }
    pass Wireframe
    {
        SetRasterizerState(RSTrailWireframe);
        SetDepthStencilState(DSSDefault, 0);
        SetBlendState(BSAlphaBlend, float4(0.f, 0.f, 0.f, 0.f), 0xffffffff);
        VertexShader = compile vs_5_0 VS_MAIN();
        GeometryShader = NULL;
        PixelShader = compile ps_5_0 PS_MAIN_WIREFRAME();
    }
    pass AlphaOnly
    {
        SetRasterizerState(RSCullNone);
        SetDepthStencilState(DSSTrailReadOnly, 0);
        SetBlendState(BSAlphaBlend, float4(0.f, 0.f, 0.f, 0.f), 0xffffffff);
        VertexShader = compile vs_5_0 VS_MAIN();
        GeometryShader = NULL;
        PixelShader = compile ps_5_0 PS_TRAIL_ALPHA();
    }
}