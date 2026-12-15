#pragma once

#include "shader_variable.h"
#include "spans.hpp"

namespace renderer
{
	using namespace ZeroXBridge;

	struct ShaderProgramView
	{
		DynamicSpan<ShaderVariable, true> attributes;
		DynamicSpan<ShaderVariable, true> uniforms;
	};
}
