/* INCLUDES */
/* Environment */
#include <90. Environment/_.h>

/* UI */
#include "../UIManager.h"
#include <20. UI/95. Basics/Basics.h>

/* ImGUI */
#ifdef VERITAS_IMGUI
#include <20. UI/90. Externals/ImGUI_/imgui.h>
#ifdef VERITAS_WIN
#include <20. UI/90. Externals/ImGUI_/imgui_impl_win32.h>
#endif
#include <20. UI/90. Externals/ImGUI_/imgui_impl_dx11.h>

#include <90. Modules/60. Platform_/70. Sources/20. App/App.h>

/* Declaration */
using namespace ImGui;


/* UTILITIES */
VERITAS_BEGIN
void UIManager::Initialize()
{
	IMGUI_CHECKVERSION();
	CreateContext();
	StyleColorsDark();

	ImGuiIO& io = GetIO();
	io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;
	io.ConfigFlags |= ImGuiConfigFlags_ViewportsEnable;
	io.IniFilename = "imgui.ini";

	_uIs = Move(UIEnvironment::UIs);

	ImGui_ImplWin32_Init(UIEnvironment::HWnd);
	ImGui_ImplDX11_Init(UIEnvironment::Device, UIEnvironment::Context);
}

void UIManager::Update()
{
	ImGui_ImplDX11_NewFrame();
	ImGui_ImplWin32_NewFrame();
	NewFrame();

	if (_focused)
	{
		if (!ImGui::IsWindowHovered(ImGuiHoveredFlags_AllowWhenBlockedByPopup | ImGuiFocusedFlags_AnyWindow) &&
			(ImGui::IsMouseClicked(ImGuiMouseButton_Right) || ImGui::IsMouseClicked(ImGuiMouseButton_Left)))
            SetFocused(SMART_PTRS::WeakPtr<UI>{});
	}

	for (auto& uI : _uIs)
	{
		uI->Update();
	}

	Render();
	ImGui_ImplDX11_RenderDrawData(GetDrawData());

	if (GetIO().ConfigFlags & ImGuiConfigFlags_ViewportsEnable)
	{
		UpdatePlatformWindows();
		RenderPlatformWindowsDefault();
	}
}

void UIManager::Shutdown()
{
	ImGui_ImplDX11_Shutdown();
	ImGui_ImplWin32_Shutdown();
	DestroyContext();
}

void UIManager::SetFocused(SMART_PTRS::WeakPtr<UI> uI)
{
	if (uI == _focused)
		return;

	if (_focused)
		_focused->FocusOff();

	_focused = Move(uI);

	if (_focused)
	{
		ImGui::SetWindowFocus();
		_focused->FocusOn();
	}
	else
	{
		ImGui::SetWindowFocus(nullptr);
	}
}
VERITAS_END
#endif