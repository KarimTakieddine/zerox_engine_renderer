#pragma once

#include <zerox_memory_header.h>

namespace renderer
{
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
		LAST					= SHADER_VARIABLE_NAMES
	};
}
