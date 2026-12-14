#pragma once

#include "shader_variable.h"

namespace renderer
{
	inline constexpr ShaderVariable kEmptyShaderVariable = {
		.location	= -1,
		.type		= GPUDataType::UNKNOWN,
		.count		= 0
	};

	struct alignas(16) EntityBindings
	{
		const ShaderVariable* positionAttribute	{ &kEmptyShaderVariable };
		const ShaderVariable* colorAttribute	{ &kEmptyShaderVariable };
		const ShaderVariable* uvAttribute		{ &kEmptyShaderVariable };
		const ShaderVariable* modelUniform		{ &kEmptyShaderVariable };
		const ShaderVariable* uvUniform			{ &kEmptyShaderVariable };
		const ShaderVariable* colorUniform		{ &kEmptyShaderVariable };
		const ShaderVariable* tileSizeUniform	{ &kEmptyShaderVariable };
		const ShaderVariable* layerUniform		{ &kEmptyShaderVariable };
	};
}
