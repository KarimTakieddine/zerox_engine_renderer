#pragma once

#include "renderer_constants.h"

namespace renderer
{
	struct alignas(16) ShaderVariable
	{
		const char* name{ nullptr };
		i32 location	{ -1 };
		GPUDataType type{ GPUDataType::UNKNOWN };
		u16 count		{ 1 };
	};
}
