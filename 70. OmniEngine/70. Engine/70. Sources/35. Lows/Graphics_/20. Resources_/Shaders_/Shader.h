#pragma once

#include <90. Modules/90. Foundation_/70. Sources/50. Containers/50. String_s/50. _s/10. All/_.h>
#include <70. OmniEngine/70. Engine/70. Sources/35. Lows/Graphics_/20. Resources_/BaseResource.h>
#include <70. OmniEngine/70. Engine/70. Sources/45. Basics/20. Advenceds_/Variables.h>
#include <70. OmniEngine/70. Engine/70. Sources/45. Basics/20. Advenceds_/Functions.h>

ENGINE_BEGIN
class C_Shader : public BaseResource
{
private:
	using SuperType = BaseResource;


public:
	virtual ~C_Shader() {}


public:
	bool Verify() const override
	{
		return SuperType::Verify() && _blob;
	}


protected:
	friend class ResourceManager;

	virtual void Create(
		const STRINGS::UTFString& hlslName,
		const STRINGS::UTFString& shaderName,
		const STRINGS::UTFString& shaderVer)
	{
		ERROR_IF_H_NOT(D3DCompileFromFile(
			STRINGS::ToWide(ShaderSourcesPath + hlslName).data(),
			nullptr,
			D3D_COMPILE_STANDARD_FILE_INCLUDE,
			shaderName.data(),
			shaderVer.data(),
			D3DCOMPILE_DEBUG | D3DCOMPILE_SKIP_OPTIMIZATION,
			0,
			_blob.GetAddressOf(), nullptr));
	}
	

public:
	const auto& GetBlob() const { return _blob; }

private:
	HardWarePtr<ID3DBlob> _blob;

};
ENGINE_END