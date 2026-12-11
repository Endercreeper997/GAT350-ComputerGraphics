#include "Lighting.hlsli"
#include "uniforms.hlsli"
#include "utils.hlsli"

Texture2D<float4> basemap_texture : register(t0, FRAGMENT_TEXTURE_SPACE);
SamplerState basemap_sampler : register(s0, FRAGMENT_TEXTURE_SPACE);

cbuffer FrameUniforms : register(FRAME_SLOT, FRAGMENT_UNIFORM_SPACE)
{
    Frame frame;
}

cbuffer MaterialUniforms : register(MATERIAL_SLOT, FRAGMENT_UNIFORM_SPACE)
{
    Material material;
}

struct Input
{
    float2 texcoord : TEXCOORD0;
    float3 position : SV_Position;

};

float4 main(Input input) : SV_Target0
{
    float2 uv = input.texcoord;
    
    if (material.iparams[0] & WAVE)
    {
        // wavy/warp    
        uv.x = uv.x + sin((frame.time * 3.0) + (uv.y * 20.0)) * 0.01;
    }
        
    if (material.iparams[0] & PIXELATE)
    {
        // pixelate: snap the uv to a 100 x 100 grid of blocks
        uv = floor(uv * 200.0) / 200.0;
        // 6.7 -> 6 //floor 
        // 6.2 -> 7 //ceiling    
    }
    
    float3 color = basemap_texture.Sample(basemap_sampler, uv).rgb;
    
    
    if (material.iparams[0] & TINT)
    {
        // tint: multiply the color by a tint color
        color *= material.baseColor.rgb;
        
    }
    
    if (material.iparams[0] & GRAYSCALE)
    { 
        // grayscale: replace the color with its brightness
        color = dot(color, float3(0.299, 0.587, 0.114));
    }
    
    if (material.iparams[0] & INVERT)
    {
        color = float3(1, 1, 1) - color;
        
    }
    /*
    if (material.iparams[0] & SCANLINE)
    {
        // scanline: darken one row of pixels out of every 3
        if (fmod(input.position.y, 3.0) < 1.0) color *= 0.5;
    }
    
    // vignette: darker the farther from the center
    float d = distance(uv, float2(0.5, 0.5));
    color *= 1.0 - smoothstep(0.3, 0.8, d);
    
    // posterize: round each channel to a few levels
    float levels = max(2.0, (float) 5);
    color = floor(color * (levels - 1.0) + 0.5) / (levels - 1.0);
    
    // grain: a random value per pixel, new every frame
    float noise = Random(input.position.xy + frame.time);
    color += (noise - 0.5) * 0.25; // 0.5 <-> -0.5
    
    //brightness
    color += material.params[1];
    
    */
    
    
    return float4(color, 1);
}
