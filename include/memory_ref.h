#pragma once

#include <zerox_types.h>

namespace renderer
{
	using namespace ZeroXBridge;

	struct MemoryRef
	{
		usize index	{ 0 };
		usize offset{ 0 };
	};
}
