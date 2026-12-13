#ifdef VERITAS_WIN
/* PRAGMAS */
#pragma once


/* INCLUDES */
/* Basic */
#include <windows.h>
#include <90. Modules/90. Foundation_/70. Sources/70. Primitives/_s.h>
#include <90. Modules/80. StringInterning_/70. Sources/40. Tag/Tag.h>

/* Platform */
#include <90. Modules/60. Platform_/70. Sources/90. Environment/_.h>


PLATFORM_BEGIN
/* TYPES */
struct WindowDesc
{
	/* Identity */
	STRINGS::Tag _Name;
	STRINGS::Tag _ClassName;

	/* Bounds */
	int32 _Height;
	int32 _Width;
	int32 _Y;
	int32 _X;

	/* Platform */
	HICON _HIcon;
	WNDPROC _Proc;
	HINSTANCE _HInstance;
};

class Window
{
public:
	/* CYCLES */
	PLATFORM_API Window(const WindowDesc& w);


	/* UTILITIES */
	/* Size */
	PLATFORM_API uint32 GetHeight() const;
	PLATFORM_API uint32 GetWidth() const;

	/* Window */
	HWND Get() const { return _raw; }


private:
	/* FIELDS */
	HWND _raw;
};
PLATFORM_END
#endif