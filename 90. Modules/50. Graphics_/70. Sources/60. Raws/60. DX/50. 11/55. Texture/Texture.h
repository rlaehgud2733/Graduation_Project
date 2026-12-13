/* PRAGMAS */
#pragma once


/* INCLUDES */
/* Basic */
#include <90. Modules/50. Graphics_/70. Sources/90. Environment/_.h>
#ifdef VERITAS_DX11
#include <windows.h>
#include <d3d11.h>
#include <90. Modules/90. Foundation_/70. Sources/60. Allocation/_.h>

/* SmartPtrs */
#include <90. Modules/80. SmartPtrs_/70. Sources/50. Ptrs/40. Weak_/WeakPtr.h>
#include <90. Modules/80. SmartPtrs_/70. Sources/50. Ptrs/30. Strong_s/Unique_/UniquePtr.h>

/* Obj */
#include <90. Modules/50. Graphics_/70. Sources/80. Obj/Obj.h>


GRAPHICS_BEGIN
/* TYPES */
struct TextureDesc
{
	/* Setting */
	D3D11_BIND_FLAG _Flags{};
	DXGI_FORMAT _Format{};

	/* Size */
	UINT _Height = 0;
	UINT _Width = 0;
};

class Texture : public Obj
{
public:
	/* CYCLES */
	GRAPHICS_API Texture(const TextureDesc& t);


	/* UTILITIES */
	SMART_PTRS::WeakPtr<ID3D11Texture2D> Get() const { return _raw; }


private:
	/* FIELDS */
	SMART_PTRS::UniquePtr<ID3D11Texture2D, ALLOCATION::ReleaseDeleter> _raw;
};
GRAPHICS_END
#endif