#pragma once

#include <bump_allocator.hpp>
#include <zerox_types.h>

#include "api_memory.hpp"
#include "live_mesh.hpp"
#include "memory_ref.h"
#include "shader_program_view.h"

namespace renderer
{
	struct ShaderVariable;

	inline constexpr size_t DATA_ALIGNMENT = 16;

	using Allocator = BumpAllocator<DATA_ALIGNMENT>;

	using namespace ZeroXBridge;

	enum class ShaderType : u8
	{
		VERTEX		= 0,
		FRAGMENT	= 1,
		GEOMETRY	= 2
	};

	enum class DrawType : u8
	{
		STATIC	= 0,
		DYNAMIC = 1,
		STREAM	= 2
	};

	usize allocateApiMemory(Allocator* allocator, usize bufferCount, usize vertexArrayCount, usize textureCount);
	MutableApiMemory readApiMemory(Allocator* allocator, usize* offset);
	void initializeApiMemory(const MutableApiMemory& memory);
	void freeApiMemory(const ConstApiMemory& memory);

	usize allocateMeshes(Allocator* allocator, const ConstMeshView* meshes, usize count);
	usize allocateMeshBuffers(Allocator* allocator, usize count, const ConstApiMemory& memory);
	bool uploadLiveMesh(const ConstLiveMesh& liveMesh, DrawType drawType);

	MutableMeshView getMesh(const Allocator* allocator, const MemoryRef& ref);
	ConstMeshView getConstMesh(const Allocator* allocator, const MemoryRef& ref);
	MutableLiveMesh getLiveMesh(const Allocator* allocator, const MemoryRef& meshRef, const MemoryRef& buffersRef);
	ConstLiveMesh getConstLiveMesh(const Allocator* allocator, const MemoryRef& meshRef, const MemoryRef& buffersRef);

	u32 createShader(ShaderType type);
	bool setShaderSource(u32 shader, const char* source);
	bool isCompiled(u32 shader);
	bool compileShader(u32 shader);
	void freeShader(u32 shader);

	usize allocateShaders(Allocator* allocator, const u32* shaders, usize count);

	u32 createShaderProgram();
	bool attachShader(u32 program, u32 shader);
	bool detachShader(u32 program, u32 shader);
	bool isLinked(u32 program);
	bool link(u32 program);
	void freeShaderProgram(u32 program);

	usize allocateShaderPrograms(Allocator* allocator, const u32* programs, usize count);

	void getProgramMembers(u32 program, i32* attributeCount, i32* uniformCount);
	usize allocateShaderVariables(Allocator* allocator, u32 program);
	void initializeShaderAttribute(ShaderVariable* variable, char* name, u32 program, usize index);
	void initializeShaderUniform(ShaderVariable* variable, char* name, u32 program, usize index);
	void initializeShaderVariables(const Allocator* allocator, u32 program, usize* offset);

	u32 getShaderProgram(const Allocator* allocator, const MemoryRef& ref);
	ShaderProgramView getProgramView(const Allocator* allocator, const MemoryRef& ref);
}
