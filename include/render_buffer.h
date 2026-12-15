#pragma once

#include <zerox_types.h>

namespace renderer
{
	using namespace ZeroXBridge;

	struct RenderBuffer
	{
		u32 texture		{ 0 };
		u32 frameBuffer	{ 0 };
	};
}
