#pragma once

#include <zerox_memory_header.h>
#include <zerox_types.h>

namespace renderer
{
	using namespace ZeroXBridge;

	enum class MemoryType : uint32_t
	{
		VERTEX_DATA				= ZeroXBridge::MemoryType::IMPLEMENTATION_DEFINED_10,
		ELEMENT_DATA			= ZeroXBridge::MemoryType::IMPLEMENTATION_DEFINED_11,
		BUFFER					= ZeroXBridge::MemoryType::IMPLEMENTATION_DEFINED_12,
		VERTEX_ARRAY			= ZeroXBridge::MemoryType::IMPLEMENTATION_DEFINED_13,
		TEXTURE					= ZeroXBridge::MemoryType::IMPLEMENTATION_DEFINED_14,
		MESH_BUFFER				= ZeroXBridge::MemoryType::IMPLEMENTATION_DEFINED_15,
		SHADER					= ZeroXBridge::MemoryType::IMPLEMENTATION_DEFINED_16,
		SHADER_PROGRAM			= ZeroXBridge::MemoryType::IMPLEMENTATION_DEFINED_17,
		SHADER_ATTRIBUTE		= ZeroXBridge::MemoryType::IMPLEMENTATION_DEFINED_18,
		SHADER_UNIFORM			= ZeroXBridge::MemoryType::IMPLEMENTATION_DEFINED_19,
		SHADER_VARIABLE_NAMES	= ZeroXBridge::MemoryType::IMPLEMENTATION_DEFINED_20,
		CAMERA					= ZeroXBridge::MemoryType::IMPLEMENTATION_DEFINED_21,
		SHADER_UNIFORM_BLOCK	= ZeroXBridge::MemoryType::IMPLEMENTATION_DEFINED_22,
		RENDER_ENTITY_BINDINGS	= ZeroXBridge::MemoryType::IMPLEMENTATION_DEFINED_23,
		RENDER_BATCH_2D			= ZeroXBridge::MemoryType::IMPLEMENTATION_DEFINED_24,
		RENDER_BATCH_3D			= ZeroXBridge::MemoryType::IMPLEMENTATION_DEFINED_25,
		RENDER_BATCH_DATA		= ZeroXBridge::MemoryType::IMPLEMENTATION_DEFINED_26,
		LAST					= RENDER_BATCH_DATA
	};

	inline constexpr size_t ALLOCATOR_ALIGNMENT = 16;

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

	enum class DrawMode : u64
    {
        TRIANGLES   = 0,
        LINES       = 1
    };

	enum class GPUDataType : uint16_t
	{
		UNKNOWN				= 0,
		INT					= 1,
		UINT				= 2,
		FLOAT				= 3,
		UVEC_2				= 4,
		VEC_2				= 5,
		VEC_3				= 6,
		VEC_4				= 7,
		MAT_4				= 8,
		SAMPLER_2D			= 9,
		SAMPLER_2D_ARRAY	= 10
	};

	constexpr size_t MAX_SHADER_VARIABLE_NAME_LENGTH = 1 << 4;
}
