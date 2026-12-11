#pragma once

#include <zerox_types.h>

#include "mesh_view.h"

namespace renderer
{
	using namespace ZeroXBridge;

	struct MeshBuffers;

	struct LiveMesh
	{
		MeshView mesh;
		MeshBuffers* buffers{ nullptr };
	};
}
