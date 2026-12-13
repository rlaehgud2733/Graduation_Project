#pragma once


#include <70. OmniEngine/70. Engine/70. Sources/45. Basics/Types.h>
#include <90. Modules/90. Foundation_/70. Sources/20. UI/00. Public/Public.h>
#include <90. Modules/90. Foundation_/70. Sources/50. Containers/50. DataStructure_s/50. _s/Queue.h>

ENGINE_BEGIN
class CConsole : public UI
{
private:
	friend class UIManager;


private:
	using SuperType = UI;


private:
	void Update() override;


public:
	// TODO
	void LogNormal(const STRINGS::UTFString& mgs);
	void LogNormal(STRINGS::UTFString&& msg);

	void LogWarning(const STRINGS::UTFString& msg);
	void LogWarning(STRINGS::UTFString&& msg);

	void LogError(const STRINGS::UTFString& msg);
	void LogError(STRINGS::UTFString&& msg);


private:
	DATA_STRUCTURES::Queue<STRINGS::UTFString> _logs;

};
ENGINE_END