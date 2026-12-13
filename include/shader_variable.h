#pragma once

#include <cstdint>

#include "renderer_constants.h"

namespace renderer
{
	struct alignas(16) ShaderVariable
	{
		const char* name{ nullptr };
		int location	{ -1 };
		GPUDataType type{ GPUDataType::UNKNOWN };
		uint16_t count	{ 1 };
	};
}
