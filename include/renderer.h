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

	enum class ShaderType : u8
	{
		VERTEX		= 0,
		FRAGMENT	= 1,
		GEOMETRY	= 2
	};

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

	u32 createShader(ShaderType type);
	bool setShaderSource(u32 shader, const char* source);
	bool isCompiled(u32 shader);
	bool compileShader(u32 shader);
	bool loadShader(u32 shader, const char* source);

	void freeShader(u32 shader);

	void freeApiMemory(const ApiMemory& memory);
}
