#include <cstring>

#include <padding.h>
#include <zerox_memory_header.h>

#include "mesh_buffers.h"
#include "renderer.h"
#include "renderer_constants.h"

namespace
{
	using namespace ZeroXBridge;

	usize getMemoryBlockSize(const MemoryHeader* header)
	{
		const usize unalignedSize = sizeof(MemoryHeader) + ( static_cast<usize>(header->count) * header->size );

		return unalignedSize + padding::getPaddingBytes(renderer::DATA_ALIGNMENT, unalignedSize);
	}

	template<typename T, renderer::MemoryType M>
	T* allocateMemoryBlock(renderer::Allocator* allocator, usize count, const T* data, usize* size)
	{
		const auto* header = allocator->requestMemory<MemoryHeader>(
			MemoryHeader{
				.count	= static_cast<u32>(count),
				.type	= static_cast<ZeroXBridge::MemoryType>(M),
				.size	= sizeof(T)
			});

		if (size)
		{
			*size += getMemoryBlockSize(header);
		}

		if (count == 0)
		{
			return nullptr;
		}

		T* blockData = allocator->requestMemoryArray<T>(count);

		if (data)
		{
			std::memcpy(blockData, data, count * sizeof(T));
		}

		return blockData;
	}

	template<typename T, renderer::MemoryType M>
	std::span<T> readMemoryBlock(u8* rawData, usize* offset)
	{
		const usize headerOffset = *offset;

		const auto* header = reinterpret_cast<const MemoryHeader*>(rawData + headerOffset);

		*offset += getMemoryBlockSize(header);

		if (header->type != static_cast<ZeroXBridge::MemoryType>(M))
		{
			return { };
		}

		const usize count = static_cast<usize>(header->count);

		if (count == 0)
		{
			return { };
		}

		return { reinterpret_cast<T*>(rawData + headerOffset + sizeof(MemoryHeader)), count };
	}
}

namespace renderer
{
	usize allocateApiMemory(Allocator* allocator, usize bufferCount, usize vertexArrayCount, usize textureCount)
	{
		usize allocatedSize{ 0 };

		::allocateMemoryBlock<u32, MemoryType::BUFFER>(allocator, bufferCount, nullptr, &allocatedSize);
		::allocateMemoryBlock<u32, MemoryType::VERTEX_ARRAY>(allocator, vertexArrayCount, nullptr, &allocatedSize);
		::allocateMemoryBlock<u32, MemoryType::TEXTURE>(allocator, textureCount, nullptr, &allocatedSize);

		return allocatedSize;
	}

	ApiMemory readApiMemory(Allocator* allocator, usize* offset)
	{
		auto* rawData = reinterpret_cast<u8*>(allocator->peek());

		return {
			.buffers		= readMemoryBlock<u32, MemoryType::BUFFER>(rawData, offset),
			.vertexArrays	= readMemoryBlock<u32, MemoryType::VERTEX_ARRAY>(rawData, offset),
			.textures		= readMemoryBlock<u32, MemoryType::TEXTURE>(rawData, offset)
		};
	}

	usize allocateMeshes(Allocator* allocator, const ConstMeshView* meshes, usize count)
	{
		usize allocatedSize{ 0 };

		for (usize i = 0; i < count; ++i)
		{
			const ConstMeshView* mesh = meshes + i;

			const auto& meshVertices = mesh->vertices;
			const auto& meshElements = mesh->elements;

			::allocateMemoryBlock<Vertex, MemoryType::VERTEX_DATA>(allocator, meshVertices.size(), meshVertices.data(), &allocatedSize);
			::allocateMemoryBlock<u32, MemoryType::ELEMENT_DATA>(allocator, meshElements.size(), meshElements.data(), &allocatedSize);
		}

		return allocatedSize;
	}

	usize allocateMeshBuffers(Allocator* allocator, usize count, const ApiMemory& memory)
	{
		const usize bufferCount = count << 1;
		
		const auto& bufferIds = memory.buffers;

		if (bufferCount > bufferIds.size())
		{
			return 0;
		}

		usize allocatedSize{ 0 };

		const u32* bufferIdData = bufferIds.data();

		auto* meshBuffers = ::allocateMemoryBlock<MeshBuffers, MemoryType::MESH_BUFFER>(allocator, count, nullptr, &allocatedSize);

		for (usize i = 0; i < count; ++i)
		{
			*(meshBuffers + i) = {
				*bufferIdData++,
				*bufferIdData++
			};
		}

		return allocatedSize;
	}

	MutableMeshView getMesh(const Allocator* allocator, const MemoryRef& ref)
	{
		auto* allocatorStart = reinterpret_cast<u8*>(allocator->peek());

		const usize allocatedSize = static_cast<usize>(allocator->getLiveSizeInBytes());

		usize meshIndex	{ 0 };
		usize meshOffset{ ref.offset };

		while (meshOffset < allocatedSize)
		{
			MutableMeshView mesh = {
				.vertices = ::readMemoryBlock<Vertex, MemoryType::VERTEX_DATA>(allocatorStart, &meshOffset),
				.elements = ::readMemoryBlock<u32, MemoryType::ELEMENT_DATA>(allocatorStart, &meshOffset)
			};

			const auto& vertices = mesh.vertices;
			const auto& elements = mesh.elements;

			if (vertices.size() == 0 || elements.size() == 0)
			{
				++meshIndex;
				continue;
			}

			if (meshIndex == ref.index)
			{
				return mesh;
			}

			++meshIndex;
		}

		return { };
	}

	ConstMeshView getConstMesh(const Allocator* allocator, const MemoryRef& ref)
	{
		return toConst(getMesh(allocator, ref));
	}

	MutableLiveMesh getLiveMesh(const Allocator* allocator, const MemoryRef& meshRef, const MemoryRef& buffersRef)
	{
		MutableLiveMesh result{ .mesh = getMesh(allocator, meshRef) };

		usize buffersOffset	{ buffersRef.offset };
		auto buffers = ::readMemoryBlock<MeshBuffers, MemoryType::MESH_BUFFER>(reinterpret_cast<u8*>(allocator->peek()), &buffersOffset);

		const usize buffersIndex = buffersRef.index;

		if (buffersIndex >= buffers.size())
		{
			return result;
		}

		result.buffers = buffers.data() + buffersIndex;

		return result;
	}

	ConstLiveMesh getConstLiveMesh(const Allocator* allocator, const MemoryRef& meshRef, const MemoryRef& buffersRef)
	{
		return toConst(getLiveMesh(allocator, meshRef, buffersRef));
	}
}