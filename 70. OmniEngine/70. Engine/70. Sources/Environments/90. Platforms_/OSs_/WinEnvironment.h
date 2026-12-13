/* PRAGAMS */
#pragma once


/* INCLUDES */
/* Environment */
#include <90. Modules/90. Foundation_/70. Sources/90. Environment/_.h>
#include <90. Modules/90. Foundation_/70. Sources/80. Assertion/_.h>

#ifdef VERITAS_WIN
#include <windows.h>
#include <windowsx.h>
#include <wrl.h>


/* DEFINES */
#define PLATFORM_CALLBACK_FRIEND friend LRESULT CALLBACK ::WndProc(HWND, UINT, WPARAM, LPARAM)
#define PLATFORM_ENTRY_FRIEND friend int APIENTRY ::WinMain(_In_ HINSTANCE, _In_opt_ HINSTANCE, _In_ LPSTR, _In_ int)
#define ERROR_IF_H_NOT(hExpression) ASSERT(SUCCEEDED(hExpression)) 


/* Declaration */
LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);
int APIENTRY WinMain(_In_ HINSTANCE, _In_opt_ HINSTANCE, _In_ LPSTR, _In_ int);


/* TYPES */
using RawApp = HINSTANCE;
using RawWindow = HWND;
#endif