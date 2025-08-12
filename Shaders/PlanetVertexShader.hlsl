struct VS_IN
{
    float3 pos : POSITION;
    float3 normal : NORMAL;
    float2 tex : TEXCOORD0;
};

struct VS_OUT
{
    float4 pos : SV_POSITION;
    float3 worldNormal : NORMAL;
    float2 tex : TEXCOORD0;
    float3 worldPos : TEXCOORD1;
};

cbuffer MatrixBuffer : register(b0)
{
    matrix mvp;
    matrix world;
    float3 lightDirection;
    float lightIntensity;
    float3 lightColor;
    float specularIntensity;
    float3 ambientColor;
    float ambientIntensity;
    float3 lightPosition;
    float padding1;
    float3 cameraPosition;
    float emissiveIntensity;
    float3 emissiveColor;
    float padding2;
};

VS_OUT main(VS_IN input)
{
    VS_OUT output;
    
    output.pos = mul(float4(input.pos, 1.0f), mvp);
    output.worldNormal = mul(float4(input.normal, 0.0f), world).xyz;
    output.tex = input.tex;
    output.worldPos = mul(float4(input.pos, 1.0f), world).xyz;
    
    return output;
}