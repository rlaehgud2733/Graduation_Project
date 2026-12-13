#include "CConsole.h"
#include <90. Modules/90. Foundation_/70. Sources/20. UI/00. Public/Public.h>

ENGINE_BEGIN
void CConsole::Update()
{
	if (Begin("Console"))
	{
		while (!_logs.empty())
		{
			/* TODO: 로그별로 색을 입혀 띄우기
					 ImGui::TextColored
			*/
			// _logs.front()->Print();
			// _logs.pop();
		}
	}
	End();
}


void CConsole::LogNormal(const STRINGS::UTFString& msg)
{
	// _logs.push(SMART_PTRS::UniquePtr<Log_Normal>(msg));
}

void CConsole::LogNormal(STRINGS::UTFString&& msg)
{
	// _logs.push(SMART_PTRS::UniquePtr<Log_Normal>(move(msg)));
}

void CConsole::LogWarning(const STRINGS::UTFString& msg)
{
	// _logs.push(SMART_PTRS::UniquePtr<WarningLog>(msg));
}

void CConsole::LogWarning(STRINGS::UTFString&& msg)
{
	// _logs.push(SMART_PTRS::UniquePtr<WarningLog>(move(msg)));
}

void CConsole::LogError(const STRINGS::UTFString& msg)
{
	// _logs.push(SMART_PTRS::UniquePtr<ErrorLog>(msg));
}

void CConsole::LogError(STRINGS::UTFString&& msg)
{
	// _logs.push(SMART_PTRS::UniquePtr<ErrorLog>(move(msg)));
}
ENGINE_END