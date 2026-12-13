#pragma once

#include <70. OmniEngine/70. Engine/70. Sources/35. Lows/Graphics_/20. Resources_/BaseResource.h>


ENGINE_BEGIN
class RasterizerState : public BaseResource
{
public:
	RasterizerState();

public:
	void Bind();

private:
	HardWarePtr<ID3D11RasterizerState> _source;

};
ENGINE_END