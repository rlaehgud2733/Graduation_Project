#pragma once

#include <90. Modules/50. Graphics_/70. Sources/60. Raws/60. DX/50. 11/70. Device/Device.h>
#include <90. Modules/50. Graphics_/70. Sources/60. Raws/60. DX/50. 11/60. Context/Context.h>
#include <70. OmniEngine/70. Engine/70. Sources/Environments/Environment.h>
#include <70. OmniEngine/70. Engine/70. Sources/45. Basics/Types.h>
#include <70. OmniEngine/70. Engine/70. Sources/35. Lows/Graphics_/20. Resources_/BaseResource.h>
#include <70. OmniEngine/70. Engine/70. Sources/35. Lows/Graphics_/20. Resources_/Enums.h>
#include <30. Systems/Rendering_/RenderingSystem.h>

ENGINE_BEGIN
class InputLayout : public VERIFICATION::IVerify
{
public:

	bool Verify() const override
	{
		return _rawInputLayout;
	}


private:
	friend class C_VertexShader;
		
	void Create(const HardWarePtr<ID3DBlob>& vsBlob)
	{
		ERROR_IF_H_NOT(D3DReflect(vsBlob->GetBufferPointer(), vsBlob->GetBufferSize(), __uuidof(ID3D11ShaderReflection), reinterpret_cast<void**>(_shaderReflection.GetAddressOf())));

		D3D11_SHADER_DESC shaderDesc;

		ERROR_IF_H_NOT(_shaderReflection->GetDesc(&shaderDesc));

		DATA_STRUCTURES::ArrayList<D3D11_INPUT_ELEMENT_DESC> inputElementDesc;

		D3D11_SIGNATURE_PARAMETER_DESC paramDesc;

		
		for (uint32 i = 0; i < shaderDesc.InputParameters; ++i)
		{
			ERROR_IF_H_NOT(_shaderReflection->GetInputParameterDesc(i, &paramDesc));

			inputElementDesc.push_back(GetElementDesc(paramDesc));
		}

		ERROR_IF_H_NOT(GRAPHICS::Device::Get()->CreateInputLayout(inputElementDesc.data(), inputElementDesc.size(), vsBlob->GetBufferPointer(), vsBlob->GetBufferSize(), _rawInputLayout.GetAddressOf()));
	}

	void Update()
	{
		GRAPHICS::Context::Get()->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

		GRAPHICS::Context::Get()->IASetInputLayout(_rawInputLayout.Get());
	}


private:
	HardWarePtr<ID3D11InputLayout> _rawInputLayout;


private:
	D3D11_INPUT_ELEMENT_DESC GetElementDesc(const D3D11_SIGNATURE_PARAMETER_DESC& paramDesc)
	{
		D3D11_INPUT_ELEMENT_DESC inputElementDesc;
		inputElementDesc.SemanticName = paramDesc.SemanticName;
		inputElementDesc.SemanticIndex = paramDesc.SemanticIndex;
		inputElementDesc.AlignedByteOffset = D3D11_APPEND_ALIGNED_ELEMENT;

		STRINGS::UTFString sementicName = paramDesc.SemanticName;
		if (sementicName == "Position")
		{
			inputElementDesc.Format = DXGI_FORMAT_R32G32B32_FLOAT;
			inputElementDesc.InputSlot = static_cast<uint16>(VertexSlotType::Basic);
			inputElementDesc.InputSlotClass = D3D11_INPUT_PER_VERTEX_DATA;
			inputElementDesc.InstanceDataStepRate = 0;
		}
		else if (sementicName == "Normal")
		{
			inputElementDesc.Format = DXGI_FORMAT_R32G32B32_FLOAT;
			inputElementDesc.InputSlot = static_cast<uint16>(VertexSlotType::Basic);
			inputElementDesc.InputSlotClass = D3D11_INPUT_PER_VERTEX_DATA;
			inputElementDesc.InstanceDataStepRate = 0;
		}
		else if (sementicName == "Tangent")
		{
			inputElementDesc.Format = DXGI_FORMAT_R32G32B32_FLOAT;
			inputElementDesc.InputSlot = static_cast<uint16>(VertexSlotType::Basic);
			inputElementDesc.InputSlotClass = D3D11_INPUT_PER_VERTEX_DATA;
			inputElementDesc.InstanceDataStepRate = 0;
		}
		else if (sementicName == "TexCoord")
		{
			inputElementDesc.Format = DXGI_FORMAT_R32G32_FLOAT;
			inputElementDesc.InputSlot = static_cast<uint16>(VertexSlotType::Basic);
			inputElementDesc.InputSlotClass = D3D11_INPUT_PER_VERTEX_DATA;
			inputElementDesc.InstanceDataStepRate = 0;
		}
		else if (sementicName == "Color")
		{
			inputElementDesc.Format = DXGI_FORMAT_R32G32B32A32_FLOAT;
			inputElementDesc.InputSlot = static_cast<uint16>(VertexSlotType::Color);
			inputElementDesc.InputSlotClass = D3D11_INPUT_PER_VERTEX_DATA;
			inputElementDesc.InstanceDataStepRate = 0;
		}
		else if (sementicName == "ToW")
		{
			inputElementDesc.Format = DXGI_FORMAT_R32G32B32A32_FLOAT;
			inputElementDesc.InputSlot = static_cast<uint16>(InstanceSlotType::Transfom);
			inputElementDesc.InputSlotClass = D3D11_INPUT_PER_INSTANCE_DATA;
			inputElementDesc.InstanceDataStepRate = 1;
		}
		else if (sementicName == "ToWVP")
		{
			inputElementDesc.Format = DXGI_FORMAT_R32G32B32A32_FLOAT;
			inputElementDesc.InputSlot = static_cast<uint16>(InstanceSlotType::Transfom);
			inputElementDesc.InputSlotClass = D3D11_INPUT_PER_INSTANCE_DATA;
			inputElementDesc.InstanceDataStepRate = 1;
		}

		return inputElementDesc;
	}

private:
	HardWarePtr<ID3D11ShaderReflection> _shaderReflection;

};
ENGINE_END