Texture2D tex1 : register(t0);
Texture2D tex2 : register(t1);
SamplerState samp : register(s0);

struct PS_IN
{
    float4 pos : SV_POSITION;
    float3 normal : NORMAL;
    float2 uv : TEXCOORD0;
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

float4 main(PS_IN input) : SV_TARGET
{
    float3 n = normalize(input.normal);
    float3 lightVec = lightPosition - input.worldPos;
    float distance = length(lightVec) * 0.025f;
    float3 lightDir = normalize(lightVec);
    float attenuation = 1.0f / distance;
    float3 viewDir = normalize(cameraPosition - input.worldPos);
    float3 reflectDir = reflect(-lightDir, n);
    
    float diffuseFactor = saturate(dot(lightDir, n)) * lightIntensity * attenuation;
    float specularFactor = pow(saturate(dot(viewDir, reflectDir)), specularIntensity) * lightIntensity * attenuation;

    float4 base = tex1.Sample(samp, input.uv);
    float4 overlay = tex2.Sample(samp, input.uv);
    overlay.rgba = overlay.rrrr;
    float4 texColor = lerp(base, overlay, overlay.a);
    clip(texColor.a - 0.1f);
    float3 diffuse = lightColor * diffuseFactor;
    float3 ambient = ambientColor * ambientIntensity;
    float3 specular = lightColor * specularFactor;
    float3 emissive = emissiveColor * emissiveIntensity;

    float3 finalColor = texColor.rgb * (diffuse + ambient) + specular + emissive;
    return float4(finalColor, texColor.a);
}