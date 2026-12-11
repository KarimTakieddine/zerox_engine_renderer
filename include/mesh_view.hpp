#pragma once

#include <span>

#include <zerox_types.h>

#include "vertex.h"

namespace renderer
{
	using namespace ZeroXBridge;

    template<bool IsConst = false>
	struct MeshView
	{
		std::span<std::conditional_t<IsConst, const Vertex, Vertex>> vertices;
		std::span<std::conditional_t<IsConst, const u32, u32>> elements;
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
