/* PRAGAMS */
#pragma once


/* INCLUDES */
#include <90. Modules/90. Foundation_/70. Sources/90. Environment/_.h>
#include <90. Modules/90. Foundation_/70. Sources/20. UI/90. Externals/ImGUI_/imgui.h>
#include <90. Modules/90. Foundation_/70. Sources/20. UI/90. Externals/ImGUI_/imgui_impl_dx11.h>
#include <90. Modules/90. Foundation_/70. Sources/20. UI/90. Externals/ImGUI_/imgui_impl_win32.h>
#include <90. Modules/90. Foundation_/70. Sources/20. UI/90. Externals/ImGUI_/imgui_internal.h>
#include <90. Modules/90. Foundation_/70. Sources/20. UI/90. Externals/ImGUI_/imgui_stdlib.h>
#include <90. Modules/90. Foundation_/70. Sources/20. UI/90. Externals/ImGUI_/imstb_rectpack.h>
#include <90. Modules/90. Foundation_/70. Sources/20. UI/90. Externals/ImGUI_/imstb_textedit.h>
#include <90. Modules/90. Foundation_/70. Sources/20. UI/90. Externals/ImGUI_/imstb_truetype.h>

/* TYPES */
VERITAS_BEGIN
class UI
{
	friend class UIManager;


public:
	/* CYCLES */
	virtual ~UI() = default;


protected:
	/* REACTIONS */
	virtual void FocusOff() {}
	virtual void FocusOn() {}
	virtual void Update() {}


	/* UTILITIES */
	/* Box */
	bool Begin(const UTFCharsView& name);
	void End();

public:
	/* Click */
	bool IsClicked() const;
	bool IsRightClicked() const;
	bool IsLeftClicked() const;
};
VERITAS_END