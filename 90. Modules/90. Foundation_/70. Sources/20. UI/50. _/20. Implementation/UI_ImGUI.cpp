/* INCLUDES */
#include "../UI.h"
#include <90. Environment/_.h>
#include <20. UI/95. Basics/Basics.h>
#ifdef VERITAS_IMGUI
#include <20. UI/90. Externals/ImGUI_/imgui.h>


/* Declaration */
using namespace ImGui;


/* UTILITIES */
VERITAS_BEGIN
/* Box */
bool UI::Begin(const UTFCharsView& name) { return ImGui::Begin(name.data()); }
void UI::End() { ImGui::End(); }

/* Click */
bool UI::IsClicked() const { return IsWindowHovered(ImGuiHoveredFlags_AllowWhenBlockedByPopup) && (IsMouseClicked(ImGuiMouseButton_Right) || IsMouseClicked(ImGuiMouseButton_Left)); }
bool UI::IsRightClicked() const { return IsWindowHovered(ImGuiHoveredFlags_AllowWhenBlockedByPopup) && IsMouseClicked(ImGuiMouseButton_Right); }
bool UI::IsLeftClicked() const { return IsWindowHovered(ImGuiHoveredFlags_AllowWhenBlockedByPopup) && IsMouseClicked(ImGuiMouseButton_Left); }
VERITAS_END
#endif