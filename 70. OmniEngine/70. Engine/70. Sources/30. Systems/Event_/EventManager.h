#pragma once
#include <70. OmniEngine/70. Engine/70. Sources/45. Basics/Types.h>
#include <90. Modules/90. Foundation_/70. Sources/50. Containers/50. DataStructure_s/50. _s/Queue.h>
ENGINE_BEGIN
using EventParam = DWORD_PTR;

enum class EventType
{
	CreateGameObject,
	DeleteGameObject,
	Property,

	Count,
};

struct Event
{
public:
	Event(EventType type, DATA_STRUCTURES::ArrayList<EventParam> params = {}) : _type(type), _params(move(params)) {}

public:
	EventType _type;

	DATA_STRUCTURES::ArrayList<EventParam> _params;

};

class EventManager
{
	friend class Runner;


	EventManager() = delete;

private:
	static void Update();


public:
	static void Add(const Event& event);
	static void Add(Event&& event);


private:
	static DATA_STRUCTURES::Queue<Event> _events;
};
ENGINE_END