#pragma once

#include <zerox_types.h>

#include "spans.hpp"
#include "vertex.h"

namespace renderer
{
	using namespace ZeroXBridge;

    template<bool IsConst = false>
	struct MeshView
	{
		DynamicSpan<Vertex, IsConst> vertices;
		DynamicSpan<u32, IsConst> elements;
	};

	using MutableMeshView	= MeshView<>;
	using ConstMeshView		= MeshView<true>;

	inline constexpr ConstMeshView toConst(const MutableMeshView view)
	{
		return {
			.vertices = view.vertices,
			.elements = view.elements
		};
	}
}
