#include "HashHelper.h"

#include <25. Objects/30. Components_/Transform_/Transform.h>

#include <25. Objects/30. Components_/Renderer_/Renderer.h>

#include <25. Objects/30. Components_/Animator_/Animator.h>
#include <25. Objects/30. Components_/Rigidbody_/Rigidbody.h>

#include <35. Lows/Graphics_/20. Resources_/Buffers_/Instancing_/InstancingBuffer.h>

#include <25. Objects/35. Resources_/Mesh_/Mesh.h>

#include <25. Objects/35. Resources_/ShaderBundle_/ShaderBundle.h>

#include <25. Objects/35. Resources_/Material_/Material.h>

#include <35. Lows/Audios_/Sound.h>

#include <25. Objects/30. Components_/Sounder_/Sounder.h>

#include <25. Objects/30. Components_/Colliders_/Circle_/CircleCollider.h>

#include <25. Objects/30. Components_/Colliders_/Ractangle_/RactangleCollider.h>

#include "16. Client/Player.h"

#include "16. Client/PlayerAttackArea.h"

#include "16. Client/Enemy.h"

#include "16. Client/EnemySpawner.h"
#include <90. Modules/70. Reflection_/70. Sources/80. Basics/_s.h>

ENGINE_BEGIN
DATA_STRUCTURES::HashMap<HashType, DATA_STRUCTURES::ArrayList<STRINGS::Tag>> HashHelper::_hashStringMap
{
    {
        HashType::Component,
        {
            REFLECTION::Name<Transform>(),
            REFLECTION::Name<Renderer>(),
            REFLECTION::Name<Animator>(),
            REFLECTION::Name<Sounder>(),
            REFLECTION::Name<CircleCollider>(),
            REFLECTION::Name<RactangleCollider>(),
            REFLECTION::Name<Rigidbody>(),
            REFLECTION::Name<Player>(),
            REFLECTION::Name<PlayerAttackArea>(),
            REFLECTION::Name<Enemy>(),
            REFLECTION::Name<EnemySpawner>(),
        }
    },
};

DATA_STRUCTURES::HashMap<HashType, DATA_STRUCTURES::HashMap<STRINGS::Tag, uint32>> HashHelper::_hashEnumMap
{
    {
        HashType::GraphicsResource,
    {
    { REFLECTION::Name<C_VertexBuffer>(), static_cast<int32>(BaseResourceType::VertexBuffer)},
    { REFLECTION::Name<C_IndexBuffer>(), static_cast<int32>(BaseResourceType::IndexBuffer) },
    { REFLECTION::Name<ConstantBuffer>(), static_cast<int32>(BaseResourceType::ConstantBuffer) },
    { REFLECTION::Name<C_InstancingBuffer>(), static_cast<int32>(BaseResourceType::InstancingBuffer) },
    { REFLECTION::Name<Texture>(), static_cast<int32>(BaseResourceType::Texture) },
    { REFLECTION::Name<C_VertexShader>(), static_cast<int32>(BaseResourceType::VertexShader) },
    { REFLECTION::Name<C_PixelShader>(), static_cast<int32>(BaseResourceType::PixelShader) }
    }
    },

    {
        HashType::VertexSlot,
        {
            {REFLECTION::Name<BasicVertex>(),	static_cast<int32>(VertexSlotType::Basic)},
            {REFLECTION::Name<ColorVertex>(),	static_cast<int32>(VertexSlotType::Color) },
            {REFLECTION::Name<AnimationVertex>() , static_cast<int32>(VertexSlotType::Animation) },
        }
    },

    {
        HashType::IndexFormat,
        {
            {REFLECTION::Name<Int8Index>(), static_cast<int32>(IndexFormatType::int8) },
            {REFLECTION::Name<Int16Index>(), static_cast<int32>(IndexFormatType::int16) },
            {REFLECTION::Name<Int32Index>(), static_cast<int32>(IndexFormatType::int32) },
        }
    },

    {
        HashType::ConstantSlot,
        {
        { REFLECTION::Name<WorldConstant>(),
          static_cast<int32>(ConstantSlotType::World) },

        { REFLECTION::Name<SceneCameraConstant>(),
          static_cast<int32>(ConstantSlotType::SceneCamera) },

        { REFLECTION::Name<Animation2DConstant>(),
          static_cast<int32>(ConstantSlotType::Animation2D) },
        }
    },

    {
        HashType::InstanceSlot,
        {
            {REFLECTION::Name<TransformInstance>(), static_cast<int32>(InstanceSlotType::Transfom) },
        }
    },

    {
        HashType::EngineResource,
        {
            {REFLECTION::Name<Mesh>(), static_cast<int32>(EngineResourceType::Mesh) },

    {REFLECTION::Name<C_ShaderBundle>(), static_cast<int32>(EngineResourceType::Shader) },

    {REFLECTION::Name<Material>(), static_cast<int32>(EngineResourceType::Material) },

    {REFLECTION::Name<Animation>(), static_cast<int32>(EngineResourceType::Animation) },

    {REFLECTION::Name<Sound>(), static_cast<int32>(EngineResourceType::Sound) },
        }
    },

    {
        HashType::Component,
        {
            {REFLECTION::Name<Transform>(), static_cast<int32>(ComponentType::Transform) },

    {REFLECTION::Name<Renderer>(), static_cast<int32>(ComponentType::Renderer) },

    {REFLECTION::Name<Animator>(), static_cast<int32>(ComponentType::Animator) },

    {REFLECTION::Name<Sounder>(), static_cast<int32>(ComponentType::Sounder) },

    {REFLECTION::Name<CircleCollider>(), static_cast<int32>(ComponentType::CircleCollider) },

    {REFLECTION::Name<RactangleCollider>(), static_cast<int32>(ComponentType::RactangleCollider) },

    {REFLECTION::Name<Rigidbody>(), static_cast<int32>(ComponentType::Rigidbody) },

    {REFLECTION::Name<Player>(), static_cast<int32>(ComponentType::Player) },

    {REFLECTION::Name<PlayerAttackArea>(), static_cast<int32>(ComponentType::PlayerAttackArea) },

    {REFLECTION::Name<Enemy>(), static_cast<int32>(ComponentType::Enemy) },

    {REFLECTION::Name<EnemySpawner>(), static_cast<int32>(ComponentType::EnemySpawner) },
        }
    },
};
ENGINE_END