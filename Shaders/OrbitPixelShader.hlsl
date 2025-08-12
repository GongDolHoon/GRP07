cbuffer OrbitBuffer : register(b0)
{
    matrix mvp;
    float4 color;
};

float4 main() : SV_TARGET
{
    return color;
}