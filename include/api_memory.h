#pragma once

#include <span>

#include <zerox_types.h>

namespace renderer
{
	using namespace ZeroXBridge;

	struct ApiMemory
	{
		std::span<u32> buffers;
		std::span<u32> vertexArrays;
		std::span<u32> textures;
	};
}
