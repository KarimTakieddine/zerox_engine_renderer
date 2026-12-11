#pragma once

#include <zerox_memory_header.h>

namespace renderer
{
	enum class MemoryType : uint32_t
	{
		UNKNOWN			= 0,
		VERTEX_DATA		= ZeroXBridge::MemoryType::IMPLEMENTATION_DEFINED_10,
		ELEMENT_DATA	= ZeroXBridge::MemoryType::IMPLEMENTATION_DEFINED_11,
		BUFFER			= ZeroXBridge::MemoryType::IMPLEMENTATION_DEFINED_12,
		VERTEX_ARRAY	= ZeroXBridge::MemoryType::IMPLEMENTATION_DEFINED_13,
		TEXTURE			= ZeroXBridge::MemoryType::IMPLEMENTATION_DEFINED_14,
		MESH_BUFFER		= ZeroXBridge::MemoryType::IMPLEMENTATION_DEFINED_15,
	};
}
