#pragma once

#include <zerox_types.h>

namespace renderer
{
	using namespace ZeroXBridge;

	struct alignas(8) MeshBuffers
	{
		u32 vertex	{ 0 };
		u32 element	{ 0 };
	};
}
