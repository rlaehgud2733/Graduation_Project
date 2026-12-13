#ifndef GLOBAL_HLSL
#define GLOBAL_HLSL

#pragma pack_matrix( row_major )

struct BasicVertex_Instancing
{
    float4 position : Position;
    float3 normal : Normal;
    float3 tangent : Tangent;
    float2 uv : TexCoord;
    
    uint instanceId : SV_INSTANCEID;
    matrix toW : ToW;
    matrix toWVP : ToWVP;
};

struct BasicVertex
{
    float4 position : Position;
    float3 normal : Normal;
    float3 tangent : Tangent;
    float2 uv : TexCoord;
};

struct BasicPixel
{
    float4 position : SV_Position;
    float3 normal : Normal;
    float3 tangent : Tangent;
    float2 uv : TexCoord;
};

cbuffer WorldBuffer : register(b0)
{
    matrix toWorld;
};

cbuffer SceneCameraBuffer : register(b1)
{
    matrix toSceneView;
    matrix toSceneProjection;
    matrix toSceneViewProjection;
};

cbuffer Animation2DBuffer : register(b2)
{
    float2 _spriteOffset;
    float2 _spriteSize;
    float2 _textureSize;
}

Texture2D BasicTexture : register(t0);

SamplerState BasicSampler : register(s0);

#endif