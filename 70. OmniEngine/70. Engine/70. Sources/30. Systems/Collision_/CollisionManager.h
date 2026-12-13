#pragma once

#include <70. OmniEngine/70. Engine/70. Sources/45. Basics/Defines.h>
#include <70. OmniEngine/70. Engine/70. Sources/45. Basics/Types.h>


ENGINE_BEGIN
union CollisionID
{
public:
	struct
	{
		VERITAS::uint32 _id1;
		VERITAS::uint32 _id2;
	};
	VERITAS::uint64 _id;

	CollisionID(VERITAS::uint32 id1, VERITAS::uint32 id2) : _id1(id1), _id2(id2) {}

};

class CollisionManager
{
	friend class Runner;


	CollisionManager() = delete;

private:
	static void Update();


private:
	static DATA_STRUCTURES::HashMap<uint64, bool> _currentFrameCollisions;
};
ENGINE_END

template<>
struct HASH::Hasher<ENGINE::CollisionID>
{
	uint64 operator()(ENGINE::CollisionID other) const
	{
		return HASH::Hasher<uint64>()(other._id);
	}
};