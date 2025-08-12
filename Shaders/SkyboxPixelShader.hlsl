TextureCube tex : register(t0);
SamplerState samp : register(s0);

struct PS_IN
{
    float4 posProj : SV_POSITION;
    float3 dir : TEXCOORD;
};

float4 main(PS_IN input) : SV_TARGET
{
    return tex.Sample(samp, normalize(input.dir));
    // return float4(1.0f, 0.0f, 0.0f, 1.0f);
}