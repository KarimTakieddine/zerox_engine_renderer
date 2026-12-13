#pragma once

#include <zerox_types.h>

#include "spans.hpp"

namespace renderer
{
	using namespace ZeroXBridge;

	template<bool IsConst = false>
	struct ApiMemory
	{
		DynamicSpan<u32, IsConst> buffers;
		DynamicSpan<u32, IsConst> vertexArrays;
		DynamicSpan<u32, IsConst> textures;
	};

	using MutableApiMemory	= ApiMemory<>;
	using ConstApiMemory	= ApiMemory<true>;

	inline constexpr ConstApiMemory toConst(const MutableApiMemory& memory)
	{
		return {
			.buffers		= memory.buffers,
			.vertexArrays	= memory.vertexArrays,
			.textures		= memory.textures
		};
	}
}
