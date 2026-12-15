#pragma once

#include <bump_allocator.hpp>
#include <zerox_types.h>
#include <zerox_render_entity.h>
#include <zerox_texture.h>

#include "api_memory.hpp"
#include "camera.h"
#include "live_mesh.hpp"
#include "memory_ref.h"
#include "render_batch_view.hpp"
#include "render_batch_data.h"
#include "renderer_constants.h"
#include "shader_program_view.h"
#include "uniform_buffer.hpp"

namespace renderer
{
	struct EntityBindings;
	struct RenderBuffer;
	
	using Allocator = BumpAllocator<ALLOCATOR_ALIGNMENT>;

	using namespace ZeroXBridge;

	inline constexpr isize getByteSize(GPUDataType type)
	{
		switch (type)
		{
		case (GPUDataType::MAT_4):	return sizeof(glm::mat4);
		default:					return 0;
		}
	}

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

	usize allocateCameras(Allocator* allocator, const Camera* cameras, usize count);
	Camera* getCamera(const Allocator* allocator, const MemoryRef& ref);
	const Camera* getConstCamera(const Allocator* allocator, const MemoryRef& ref);
	f32 getFOVDegrees(const Camera* camera);
	glm::vec2 getViewportWorldDimensions(const Camera* camera, f32 nearPlane, f32 eyeZ, f32 aspect);

	usize allocateUniformBuffer(Allocator* allocator, usize blockCount);
	MutableUniformBuffer getUniformBuffer(const Allocator* allocator, const MemoryRef& ref);
	ConstUniformBuffer getConstUniformBuffer(const Allocator* allocator, const MemoryRef& ref);
	u32 getBuffer(const ConstApiMemory& memory, usize index);
	bool initializeUniformBuffer(const MutableUniformBuffer& buffer, u32 id, u32 program, const char* name, const char* const* names);
	void uploadUniformBuffer(const ConstUniformBuffer& buffer, const void* const* data, u32 id);
	void uploadCameraUniforms(const ConstUniformBuffer& buffer, const Camera& camera, u32 id);

	usize allocateEntityBindings(Allocator* allocator, usize count);
	EntityBindings* getEntityBindings(const Allocator* allocator, const MemoryRef& ref);
	const EntityBindings* getConstEntityBindings(const Allocator* allocator, const MemoryRef& ref);
	void initializeEntityBindings(const ShaderProgramView& view, EntityBindings* bindings);

	u32 getVertexArray(const ConstApiMemory& memory, usize index);
	void setVertexLayout(const EntityBindings* bindings, const MeshBuffers* buffers, u32 program, u32 vertexArray);
	usize allocateBatch2D(Allocator* allocator, const BatchData& data, usize entityCount);
	MutableBatchView2D getBatchView2D(const Allocator* allocator, const MemoryRef& ref);
	ConstBatchView2D getConstBatchView2D(const Allocator* allocator, const MemoryRef& ref);
	void renderEntity2D(const ZeroXBridge::RenderEntity2D* entity, const EntityBindings* bindings, const glm::vec2& pixelsPerUnit, usize elementCount, DrawMode drawMode);
	void renderBatch2D(const ConstBatchView2D& view, const EntityBindings* bindings, const BatchData* data, const glm::vec2& pixelsPerUnit);
	void renderBatches(const Allocator* allocator, const glm::vec2& pixelsPerUnit, usize offset, usize bindingsOffset);

	void setTextureParameters(u32 target, u32 id, TextureWrapMode wrapModeS, TextureWrapMode wrapModeT, TextureFilter minFilter, TextureFilter magFilter, bool unbind = false);
	bool uploadTexture(u32 target, u32 id, const Texture& texture, const u8* imageData);
	bool uploadTextureArray(u32 id, const Texture& texture, usize count, const u8* const* imageData);

	void initializeRenderBuffer(RenderBuffer* buffer);
	void bindRenderBuffer(const RenderBuffer* buffer);
	void freeRenderBuffer(const RenderBuffer* buffer);

	void configureFrameBuffer();
	void clearFrameBuffer();
}
