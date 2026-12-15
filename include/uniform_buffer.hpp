#pragma once

#include <zerox_types.h>

#include "renderer_constants.h"
#include "spans.hpp"

namespace renderer
{
	using namespace ZeroXBridge;

	struct alignas(16) UniformBlock
	{
		u32 index		{ 0 };
		u32 offset		{ 0 };
		u32 stride		{ 0 };
		GPUDataType type{ GPUDataType::UNKNOWN };
	};

	template<bool IsConst = false>
	struct UniformBuffer
	{
		DynamicSpan<UniformBlock, IsConst> blocks;
	};

	using MutableUniformBuffer	= UniformBuffer<>;
	using ConstUniformBuffer	= UniformBuffer<true>;

	inline constexpr ConstUniformBuffer toConst(const MutableUniformBuffer& buffer)
	{
		return {
			.blocks = buffer.blocks
		};
	}
}
