#pragma once

#include <span>

#include "vertex.h"

namespace renderer
{
	struct MeshView
	{
		std::span<Vertex> vertices;
		std::span<unsigned> elements;
	};
}
