struct VS_IN
{
    float3 pos : POSITION;
    float3 normal : NORMAL;
    float2 tex : TEXCOORD0;
};

struct VS_OUT
{
    float4 pos : SV_POSITION;
    float2 tex : TEXCOORD0;
};

cbuffer SunBuffer : register(b0)
{
    matrix mvp;
    float3 sunColor;
    float sunIntensity;
}

VS_OUT main(VS_IN input)
{
    VS_OUT output;
    
    output.pos = mul(float4(input.pos, 1.0f), mvp);
    output.tex = input.tex;
    
    return output;
}