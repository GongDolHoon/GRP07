Texture2D tex : register(t0);
SamplerState samp : register(s0);

struct PS_IN
{
    float4 pos : SV_POSITION;
    float2 uv : TEXCOORD0;
};

cbuffer SunBuffer : register(b0)
{
    matrix mvp;
    float3 sunColor;
    float sunIntensity;
};

float4 main(PS_IN input) : SV_TARGET
{
    float3 baseColor = tex.Sample(samp, input.uv).rgb;
    return float4(baseColor * sunColor * sunIntensity, 1.0f);
}