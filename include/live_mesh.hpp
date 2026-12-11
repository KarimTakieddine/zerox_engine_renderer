#pragma once

#include <zerox_types.h>

#include "mesh_view.hpp"

namespace renderer
{
	using namespace ZeroXBridge;

	struct MeshBuffers;

	template<bool IsConst = false>
	struct LiveMesh
	{
		MeshView<IsConst> mesh;
		MeshBuffers* buffers{ nullptr };
	};

	using MutableLiveMesh	= LiveMesh<>;
	using ConstLiveMesh		= LiveMesh<true>;

	inline ConstLiveMesh toConst(const MutableLiveMesh& liveMesh)
	{
		return {
			.mesh		= toConst(liveMesh.mesh),
			.buffers	= liveMesh.buffers
		};
	}
}
