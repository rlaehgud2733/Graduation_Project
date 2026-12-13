#include "ComponentHelper.h"

#include <25. Objects/30. Components_/Transform_/Transform.h>

#include <25. Objects/30. Components_/Renderer_/Renderer.h>

#include <25. Objects/30. Components_/Animator_/Animator.h>

#include <25. Objects/30. Components_/Sounder_/Sounder.h>

#include <25. Objects/30. Components_/Colliders_/Circle_/CircleCollider.h>

#include <25. Objects/30. Components_/Colliders_/Ractangle_/RactangleCollider.h>

#include <25. Objects/30. Components_/Rigidbody_/Rigidbody.h>

#include "16. Client/Player.h"

#include "16. Client/PlayerAttackArea.h"

#include "16. Client/Enemy.h"

#include "16. Client/EnemySpawner.h"
#include <90. Modules/70. Reflection_/70. Sources/80. Basics/_s.h>

ENGINE_BEGIN
DATA_STRUCTURES::HashMap<STRINGS::Tag, ComponentCreator> ComponentHelper::_creators {
	{ COMPONENT_HASH_CREATOR_PAIR(Transform) },
	{ COMPONENT_HASH_CREATOR_PAIR(Renderer) },
	{ COMPONENT_HASH_CREATOR_PAIR(Animator) },
	{ COMPONENT_HASH_CREATOR_PAIR(Animator) },
	{ COMPONENT_HASH_CREATOR_PAIR(Sounder) },
	{ COMPONENT_HASH_CREATOR_PAIR(CircleCollider) },
	{ COMPONENT_HASH_CREATOR_PAIR(RactangleCollider) },
	{ COMPONENT_HASH_CREATOR_PAIR(Rigidbody) },
	{ COMPONENT_HASH_CREATOR_PAIR(Player) },
	{ COMPONENT_HASH_CREATOR_PAIR(PlayerAttackArea) },
	{ COMPONENT_HASH_CREATOR_PAIR(Enemy) },
	{ COMPONENT_HASH_CREATOR_PAIR(EnemySpawner) },
};
ComponentCreator ComponentHelper::_nullCreator = nullptr;
ENGINE_END