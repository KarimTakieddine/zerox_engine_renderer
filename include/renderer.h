#pragma once

#include <bump_allocator.hpp>
#include <zerox_types.h>

#include "api_memory.h"
#include "live_mesh.h"
#include "memory_ref.h"

namespace renderer
{
	inline constexpr size_t DATA_ALIGNMENT = 16;

	using Allocator = BumpAllocator<DATA_ALIGNMENT>;

	using namespace ZeroXBridge;

	usize allocateApiMemory(Allocator* allocator, usize bufferCount, usize vertexArrayCount, usize textureCount);
	ApiMemory readApiMemory(Allocator* allocator, usize* offset);
	void initializeApiMemory(const ApiMemory& memory);

	usize allocateMeshes(Allocator* allocator, const MeshView* meshes, usize count);
	usize allocateMeshBuffers(Allocator* allocator, usize count, const ApiMemory& memory);

	MeshView getMesh(const Allocator* allocator, const MemoryRef& ref);
	LiveMesh getLiveMesh(const Allocator* allocator, const MemoryRef& meshRef, const MemoryRef& buffersRef);

	void freeApiMemory(const ApiMemory& memory);
}
