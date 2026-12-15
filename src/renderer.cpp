#ifdef _DEBUG
#include <cassert>
#endif
#include <cstring>
#include <new>
#include <string>

#include <glm/trigonometric.hpp>

#include <padding.h>
#include <zerox_memory_header.h>

#include "entity_bindings.h"
#include "mesh_buffers.h"
#include "renderer.h"

namespace
{
	using namespace ZeroXBridge;

	usize getMemoryBlockSize(const MemoryHeader* header)
	{
		const usize unalignedSize = static_cast<usize>(header->count) * header->size;

		return unalignedSize + padding::getPaddingBytes(renderer::ALLOCATOR_ALIGNMENT, unalignedSize);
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
			*size += sizeof(MemoryHeader);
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

		if (size)
		{
			*size += getMemoryBlockSize(header);
		}

		return blockData;
	}

	const MemoryHeader* readMemoryHeader(const u8* rawBytes, usize* offset)
	{
		auto* result = reinterpret_cast<const MemoryHeader*>(rawBytes + *offset);

#ifdef _DEBUG
		auto type = static_cast<std::underlying_type_t<MemoryType>>(result->type);

		assert(
			( type >= static_cast<std::underlying_type_t<renderer::MemoryType>>(renderer::MemoryType::VERTEX_DATA) ) &&
			( type <= static_cast<std::underlying_type_t<renderer::MemoryType>>(renderer::MemoryType::LAST) ) );
#endif

		*offset += sizeof(MemoryHeader);

		return std::launder(result);
	}

	template<typename T, renderer::MemoryType M, bool IsConst = false>
	renderer::DynamicSpan<T, IsConst> readMemoryBlock(std::conditional_t<IsConst, const u8*, u8*> rawBytes, usize* offset)
	{
		const MemoryHeader* header = readMemoryHeader(rawBytes, offset);

#ifdef _DEBUG
		assert(header);
		assert(header->size == sizeof(T));
#endif
		const usize memoryBlockOffset = *offset;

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

		return { std::launder(reinterpret_cast<std::conditional_t<IsConst, const T*, T*>>(rawBytes + memoryBlockOffset)), count };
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

	MutableApiMemory readApiMemory(Allocator* allocator, usize* offset)
	{
		auto* rawBytes = reinterpret_cast<u8*>(allocator->peek());

		return {
			.buffers = readMemoryBlock<u32, MemoryType::BUFFER>(rawBytes, offset),
			.vertexArrays = readMemoryBlock<u32, MemoryType::VERTEX_ARRAY>(rawBytes, offset),
			.textures = readMemoryBlock<u32, MemoryType::TEXTURE>(rawBytes, offset)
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

	usize allocateMeshBuffers(Allocator* allocator, usize count, const ConstApiMemory& memory)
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

		usize meshIndex{ 0 };
		usize meshOffset{ ref.offset };

		while (meshOffset < allocatedSize)
		{
			MutableMeshView mesh = {
				.vertices = ::readMemoryBlock<Vertex, MemoryType::VERTEX_DATA>(allocatorStart, &meshOffset),
				.elements = ::readMemoryBlock<u32, MemoryType::ELEMENT_DATA>(allocatorStart, &meshOffset)
			};

			const auto& vertices = mesh.vertices;
			const auto& elements = mesh.elements;

			if (!vertices.data() || !elements.data())
			{
				continue;
			}

			if (meshIndex == ref.index)
			{
				return mesh;
			}

			++meshIndex;
		}

		return {};
	}

	ConstMeshView getConstMesh(const Allocator* allocator, const MemoryRef& ref)
	{
		return toConst(getMesh(allocator, ref));
	}

	MutableLiveMesh getLiveMesh(const Allocator* allocator, const MemoryRef& meshRef, const MemoryRef& buffersRef)
	{
		MutableLiveMesh result{ .mesh = getMesh(allocator, meshRef) };

		usize buffersOffset{ buffersRef.offset };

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

	usize allocateShaders(Allocator* allocator, const u32* shaders, usize count)
	{
		usize allocatedSize{ 0 };

		::allocateMemoryBlock<u32, MemoryType::SHADER>(allocator, count, shaders, &allocatedSize);

		return allocatedSize;
	}

	usize allocateShaderPrograms(Allocator* allocator, const u32* programs, usize count)
	{
		usize allocatedSize{ 0 };

		::allocateMemoryBlock<u32, MemoryType::SHADER_PROGRAM>(allocator, count, programs, &allocatedSize);

		return allocatedSize;
	}

	usize allocateShaderVariables(Allocator* allocator, u32 program)
	{
		i32 attributeCount{ 0 };
		i32 uniformCount{ 0 };

		getProgramMembers(program, &attributeCount, &uniformCount);

		if (attributeCount < 0 || uniformCount < 0)
		{
			return 0;
		}

		usize allocatedSize{ 0 };

		::allocateMemoryBlock<char, MemoryType::SHADER_VARIABLE_NAMES>(allocator, static_cast<usize>(uniformCount + attributeCount) * MAX_SHADER_VARIABLE_NAME_LENGTH, nullptr, &allocatedSize);
		::allocateMemoryBlock<ShaderVariable, MemoryType::SHADER_ATTRIBUTE>(allocator, static_cast<usize>(attributeCount), nullptr, &allocatedSize);
		::allocateMemoryBlock<ShaderVariable, MemoryType::SHADER_UNIFORM>(allocator, static_cast<usize>(uniformCount), nullptr, &allocatedSize);

		return allocatedSize;
	}

	void initializeShaderVariables(const Allocator* allocator, u32 program, usize* offset)
	{
		auto* rawBytes = reinterpret_cast<u8*>(allocator->peek());

		const usize allocatedSize = static_cast<usize>(allocator->getLiveSizeInBytes());

		if (*offset >= allocatedSize)
		{
			return;
		}

		auto* namesBuffer = ::readMemoryBlock<char, MemoryType::SHADER_VARIABLE_NAMES>(rawBytes, offset).data();

		if (!namesBuffer)
		{
			return;
		}

		const auto shaderAttributes = ::readMemoryBlock<ShaderVariable, MemoryType::SHADER_ATTRIBUTE>(rawBytes, offset);
		const auto shaderUniforms = ::readMemoryBlock<ShaderVariable, MemoryType::SHADER_UNIFORM>(rawBytes, offset);

		const usize attributeCount = shaderAttributes.size();
		const usize uniformCount = shaderUniforms.size();

		for (usize i = 0; i < attributeCount; ++i)
		{
			initializeShaderAttribute(shaderAttributes.data() + i, namesBuffer + i * MAX_SHADER_VARIABLE_NAME_LENGTH, program, i);
		}

		for (usize i = 0; i < uniformCount; ++i)
		{
			initializeShaderUniform(shaderUniforms.data() + i, namesBuffer + (attributeCount + i) * MAX_SHADER_VARIABLE_NAME_LENGTH, program, i);
		}
	}

	u32 getShaderProgram(const Allocator* allocator, const MemoryRef& ref)
	{
		const usize index = ref.index;

		usize offset{ ref.offset };

		const auto programs = ::readMemoryBlock<u32, MemoryType::SHADER_PROGRAM, true>(reinterpret_cast<const u8*>(allocator->peek()), &offset);

		if (!programs.data() || index >= programs.size())
		{
			return 0;
		}

		return programs.data()[index];
	}

	ShaderProgramView getProgramView(const Allocator* allocator, const MemoryRef& ref)
	{
		const auto* rawBytes = reinterpret_cast<const u8*>(allocator->peek());

		usize index{ 0 };
		usize offset{ ref.offset };

		const usize allocatedSize = static_cast<usize>(allocator->getLiveSizeInBytes());

		while (offset < allocatedSize)
		{
			if (!::readMemoryBlock<char, MemoryType::SHADER_VARIABLE_NAMES, true>(rawBytes, &offset).data())
			{
				continue;
			}

			const auto attributes = ::readMemoryBlock<ShaderVariable, MemoryType::SHADER_ATTRIBUTE, true>(rawBytes, &offset);
			const auto uniforms = ::readMemoryBlock<ShaderVariable, MemoryType::SHADER_UNIFORM, true>(rawBytes, &offset);

			if (index == ref.index)
			{
				return {
					.attributes = attributes,
					.uniforms = uniforms
				};
			}

			++index;
		}

		return {};
	}

	usize allocateCameras(Allocator* allocator, const Camera* cameras, usize count)
	{
		usize allocatedSize{ 0 };

		::allocateMemoryBlock<Camera, MemoryType::CAMERA>(allocator, count, cameras, &allocatedSize);

		return allocatedSize;
	}

	Camera* getCamera(const Allocator* allocator, const MemoryRef& ref)
	{
		u8* rawBytes = reinterpret_cast<u8*>(allocator->peek());

		const usize index = ref.index;

		usize offset{ ref.offset };

		const auto cameras = ::readMemoryBlock<Camera, MemoryType::CAMERA>(rawBytes, &offset);

		Camera* cameraData = cameras.data();

		if (!cameraData || (index >= cameras.size()))
		{
			return nullptr;
		}

		return cameraData + index;
	}

	const Camera* getConstCamera(const Allocator* allocator, const MemoryRef& ref)
	{
		return getCamera(allocator, ref);
	}

	f32 getFOVDegrees(const Camera* camera)
	{
		return glm::degrees(2 * glm::atan(1.0f / camera->projection[1][1]));
	}

	glm::vec2 getViewportWorldDimensions(const Camera* camera, f32 nearPlane, f32 eyeZ, f32 aspect)
	{
		const f32 worldHeight = 2.0f * nearPlane * eyeZ * glm::tan(glm::radians(getFOVDegrees(camera) * 0.5f));

		return { worldHeight * aspect, worldHeight };
	}

	usize allocateUniformBuffer(Allocator* allocator, usize blockCount)
	{
		usize allocatedSize{ 0 };

		::allocateMemoryBlock<UniformBlock, MemoryType::SHADER_UNIFORM_BLOCK>(allocator, blockCount, nullptr, &allocatedSize);

		return allocatedSize;
	}

	MutableUniformBuffer getUniformBuffer(const Allocator* allocator, const MemoryRef& ref)
	{
		auto* rawBytes = reinterpret_cast<u8*>(allocator->peek());

		const usize allocatedSize = static_cast<usize>(allocator->getLiveSizeInBytes());

		usize index{ 0 };
		usize offset{ ref.offset };

		while (offset < allocatedSize)
		{
			const auto uniformBlocks = ::readMemoryBlock<UniformBlock, MemoryType::SHADER_UNIFORM_BLOCK>(rawBytes, &offset);

			if (!uniformBlocks.data())
			{
				continue;
			}

			if (index == ref.index)
			{
				return {
					.blocks = uniformBlocks
				};
			}

			++index;
		}

		return {};
	}

	ConstUniformBuffer getConstUniformBuffer(const Allocator* allocator, const MemoryRef& ref)
	{
		return toConst(getUniformBuffer(allocator, ref));
	}

	u32 getBuffer(const ConstApiMemory& memory, usize index)
	{
		const auto& buffers = memory.buffers;

		if (index >= buffers.size())
		{
			return 0;
		}

		return buffers.data()[index];
	}

	void uploadCameraUniforms(const ConstUniformBuffer& buffer, const Camera& camera, u32 id)
	{
#ifdef _DEBUG
		assert(id > 0);
		assert(buffer.blocks.size() == 1);
#endif
		const glm::mat4 m =
			camera.projection * glm::inverse(camera.transform) * camera.view;

		const void* matrixData[1] = { &m };

		uploadUniformBuffer(buffer, matrixData, id);
	}

	usize allocateEntityBindings(Allocator* allocator, usize count)
	{
		usize allocatedSize{ 0 };

		::allocateMemoryBlock<EntityBindings, MemoryType::RENDER_ENTITY_BINDINGS>(allocator, count, nullptr, &allocatedSize);

		return allocatedSize;
	}

	EntityBindings* getEntityBindings(const Allocator* allocator, const MemoryRef& ref)
	{
		auto* rawBytes = reinterpret_cast<u8*>(allocator->peek());

		const usize index = ref.index;

		usize offset{ ref.offset };

		const auto entityBindings = ::readMemoryBlock<EntityBindings, MemoryType::RENDER_ENTITY_BINDINGS>(rawBytes, &offset);

		EntityBindings* entityBindingsData = entityBindings.data();

		if (!entityBindingsData || (index >= entityBindings.size()))
		{
			return nullptr;
		}

		return entityBindingsData + index;
	}

	const EntityBindings* getConstEntityBindings(const Allocator* allocator, const MemoryRef& ref)
	{
		return getEntityBindings(allocator, ref);
	}

	void initializeEntityBindings(const ShaderProgramView& view, EntityBindings* bindings)
	{
		const auto& attributes = view.attributes;
		const auto& uniforms = view.uniforms;

		for (usize i = 0; i < attributes.size(); ++i)
		{
			const ShaderVariable* attribute = attributes.data() + i;

			switch (attribute->type)
			{
			case GPUDataType::VEC_2:
				bindings->uvAttribute = attribute;
				break;
			case GPUDataType::VEC_3:
			{
				const std::string name(attribute->name);

				if (name == "position")
				{
					bindings->positionAttribute = attribute;
				}
				else if (name == "color")
				{
					bindings->colorAttribute = attribute;
				}
				break;
			}
			default:
				break;
			}
		}

		for (usize i = 0; i < uniforms.size(); ++i)
		{
			const ShaderVariable* uniform = uniforms.data() + i;

			switch (uniform->type)
			{
			case GPUDataType::UINT:
				bindings->layerUniform = uniform;
				break;
			case GPUDataType::VEC_2:
				bindings->uvUniform = uniform;
				break;
			case GPUDataType::UVEC_2:
				bindings->tileSizeUniform = uniform;
				break;
			case GPUDataType::VEC_4:
				bindings->colorUniform = uniform;
				break;
			case GPUDataType::MAT_4:
				bindings->modelUniform = uniform;
				break;
			default:
				break;
			}
		}
	}

	u32 getVertexArray(const ConstApiMemory& memory, usize index)
	{
		const auto& vertexArrays = memory.vertexArrays;

		if (index >= vertexArrays.size())
		{
			return 0;
		}

		return vertexArrays.data()[index];
	}

	usize allocateBatch2D(Allocator* allocator, const BatchData& data, usize entityCount)
	{
		usize allocatedSize{ 0 };

		::allocateMemoryBlock<BatchData, MemoryType::RENDER_BATCH_DATA>(allocator, 1, &data, &allocatedSize);
		::allocateMemoryBlock<RenderEntity2D, MemoryType::RENDER_BATCH_2D>(allocator, entityCount, nullptr, &allocatedSize);

		return allocatedSize;
	}

	MutableBatchView2D getBatchView2D(const Allocator* allocator, const MemoryRef& ref)
	{
		auto* rawBytes = reinterpret_cast<u8*>(allocator->peek());

		usize index	{ 0 };
		usize offset{ ref.offset };

		const usize allocatedSize = static_cast<usize>(allocator->getLiveSizeInBytes());

		while (offset < allocatedSize)
		{
			auto* batchData = ::readMemoryBlock<BatchData, MemoryType::RENDER_BATCH_DATA>(rawBytes, &offset).data();
			if (!batchData)
			{
				continue;
			}

			const auto batch = ::readMemoryBlock<RenderEntity2D, MemoryType::RENDER_BATCH_2D>(rawBytes, &offset);

			RenderEntity2D* entities = batch.data();
			if (!entities)
			{
				continue;
			}

			if (index == ref.index)
			{
				return { .entities = batch, .data = batchData };
			}

			++index;
		}

		return { };
	}

	ConstBatchView2D getConstBatchView2D(const Allocator* allocator, const MemoryRef& ref)
	{
		return toConst(getBatchView2D(allocator, ref));
	}

	void renderBatches(const Allocator* allocator, usize offset, usize bindingsOffset)
	{
		const auto* rawBytes = reinterpret_cast<const u8*>(allocator->peek());

		const usize allocatedSize = allocator->getLiveSizeInBytes();

		while (offset < allocatedSize)
		{
			const auto* batchData = ::readMemoryBlock<BatchData, MemoryType::RENDER_BATCH_DATA, true>(rawBytes, &offset).data();
			if (!batchData)
			{
				continue;
			}

			const EntityBindings* entityBindings = getConstEntityBindings(allocator, { .index = batchData->bindingsIndex, .offset = bindingsOffset });
			if (!entityBindings)
			{
				continue;
			}

			const auto renderBatch_2d = ::readMemoryBlock<RenderEntity2D, MemoryType::RENDER_BATCH_2D, true>(rawBytes, &offset);
			if (!renderBatch_2d.data())
			{
				continue;
			}
			
			renderBatch2D({ .entities = renderBatch_2d, .data = batchData }, entityBindings, batchData);
		} 
	}
}