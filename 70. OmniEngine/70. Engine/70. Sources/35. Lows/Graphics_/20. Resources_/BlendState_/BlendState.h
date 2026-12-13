#pragma once

#include <70. OmniEngine/70. Engine/70. Sources/35. Lows/Graphics_/20. Resources_/BaseResource.h>

ENGINE_BEGIN
class BlendState : public BaseResource
{
public:
	BlendState();

public:
	void Bind();

private:
	HardWarePtr<ID3D11BlendState> _source;

};
ENGINE_END