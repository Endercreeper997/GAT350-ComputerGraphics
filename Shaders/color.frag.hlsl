#include "uniforms.hlsli"
 
TextureCube<float4> cubemap_Texture : register(t0, FRAGMENT_TEXTURE_SPACE);
SamplerState cubemap_Sampler : register(s0, FRAGMENT_TEXTURE_SPACE);
 
float4 main(float3 dir : TEXCOORD0) : SV_Target0
{
    return cubemap_Texture.Sample(cubemap_Sampler, dir);
}