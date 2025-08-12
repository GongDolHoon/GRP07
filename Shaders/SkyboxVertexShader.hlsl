struct VS_IN
{
    float3 posModel : POSITION;
};

struct VS_OUT
{
    float4 posProj : SV_POSITION;
    float3 dir : TEXCOORD;
};

cbuffer MatrixBuffer : register(b0)
{
    matrix mvp;
};

VS_OUT main(VS_IN input)
{
    VS_OUT output;
    output.posProj = mul(float4(input.posModel, 1.0f), mvp);
    output.posProj.z = output.posProj.w * 0.999999f;
    output.dir = input.posModel;
    return output;
}