#pragma once

#include <zerox_types.h>

namespace renderer
{
	using namespace ZeroXBridge;

	struct alignas(16) MemoryRef
	{
		usize index	{ 0 };
		usize offset{ 0 };
	};
}
