#include "Global.hlsl"

BasicPixel VS_Instancing(BasicVertex_Instancing input)
{
    BasicPixel output;
    
    output.position = mul(input.position, input.toWVP);
    output.normal = input.normal;
    output.tangent = input.tangent;
    output.uv = input.uv;
    
    return output;
}

BasicPixel VS(BasicVertex input)
{
    BasicPixel output;
    
    output.position = mul(input.position, toWorld);
    output.position = mul(output.position, toSceneViewProjection);
    
    output.uv = input.uv;
    
    return output;
}

BasicPixel VS_Animation2D(BasicVertex input)
{
    BasicPixel output;
    
    output.position = mul(input.position, toWorld);
    output.position = mul(output.position, toSceneViewProjection);
    
    output.uv = input.uv;
    output.uv *= _spriteSize / _textureSize;
    output.uv += _spriteOffset / _textureSize;
    
    return output;
}

float4 PS(BasicPixel input) : SV_Target
{
    float4 retColor = BasicTexture.Sample(BasicSampler, input.uv);
    return retColor;
}