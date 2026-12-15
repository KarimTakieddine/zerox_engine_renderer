#pragma once

#include "renderer_constants.h"

namespace renderer
{
	using namespace ZeroXBridge;

	struct EntityBindings;

	struct alignas(16) BatchData
	{
		const EntityBindings* bindings	{ nullptr };
		usize elementCount				{ 0 };
		DrawMode drawMode				{ DrawMode::TRIANGLES };
		u32 program						{ 0 };
		u32 vertexArray					{ 0 };
	};
}
