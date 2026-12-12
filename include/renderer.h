#pragma once

#include <bump_allocator.hpp>
#include <zerox_types.h>

#include "api_memory.h"
#include "live_mesh.hpp"
#include "memory_ref.h"

namespace renderer
{
	inline constexpr size_t DATA_ALIGNMENT = 16;

	using Allocator = BumpAllocator<DATA_ALIGNMENT>;

	using namespace ZeroXBridge;

	usize allocateApiMemory(Allocator* allocator, usize bufferCount, usize vertexArrayCount, usize textureCount);
	ApiMemory readApiMemory(Allocator* allocator, usize* offset);
	void initializeApiMemory(const ApiMemory& memory);

	usize allocateMeshes(Allocator* allocator, const ConstMeshView* meshes, usize count);
	usize allocateMeshBuffers(Allocator* allocator, usize count, const ApiMemory& memory);
	bool uploadLiveMesh(const ConstLiveMesh& liveMesh);

	MutableMeshView getMesh(const Allocator* allocator, const MemoryRef& ref);
	ConstMeshView getConstMesh(const Allocator* allocator, const MemoryRef& ref);
	MutableLiveMesh getLiveMesh(const Allocator* allocator, const MemoryRef& meshRef, const MemoryRef& buffersRef);
	ConstLiveMesh getConstLiveMesh(const Allocator* allocator, const MemoryRef& meshRef, const MemoryRef& buffersRef);

	void freeApiMemory(const ApiMemory& memory);
}
