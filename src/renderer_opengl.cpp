#include <cassert>
#include <vector>

#include <glad/gl.h>

#include <glm/gtc/type_ptr.hpp>

#include "entity_bindings.h"
#include "mesh_buffers.h"
#include "render_buffer.h"
#include "renderer.h"
#include "shader_variable.h"

namespace
{
	using renderer::ShaderType;

	constexpr GLenum shaderTypeToGLenum(ShaderType type)
	{
		switch (type)
		{
		case ShaderType::VERTEX:	return GL_VERTEX_SHADER;
		case ShaderType::FRAGMENT:	return GL_FRAGMENT_SHADER;
		case ShaderType::GEOMETRY:	return GL_GEOMETRY_SHADER;
		default:					return GL_VERTEX_SHADER;
		}
	}

	using renderer::DrawType;

	constexpr GLenum drawTypeToGLenum(DrawType type)
	{
		switch (type)
		{
		case DrawType::STATIC:	return GL_STATIC_DRAW;
		case DrawType::DYNAMIC:	return GL_DYNAMIC_DRAW;
		case DrawType::STREAM:	return GL_STREAM_DRAW;
		default:				return GL_STATIC_DRAW;
		}
	}

	using renderer::DrawMode;

	constexpr GLenum drawModeToGLenum(DrawMode mode)
	{
		switch (mode)
		{
		case DrawMode::TRIANGLES:	return GL_TRIANGLES;
		case DrawMode::LINES:		return GL_LINES;
		default:					return GL_TRIANGLES;
		}
	}

	using renderer::GPUDataType;

	constexpr GPUDataType glTypeToGPUType(GLenum type)
	{
		switch (type)
        {
        case(GL_INT):               return GPUDataType::INT;
        case(GL_UNSIGNED_INT):      return GPUDataType::UINT;
        case(GL_FLOAT):             return GPUDataType::FLOAT;
        case(GL_UNSIGNED_INT_VEC2): return GPUDataType::UVEC_2;
        case(GL_FLOAT_VEC2):        return GPUDataType::VEC_2;
        case(GL_FLOAT_VEC3):        return GPUDataType::VEC_3;
        case(GL_FLOAT_VEC4):        return GPUDataType::VEC_4;
        case(GL_FLOAT_MAT4):        return GPUDataType::MAT_4;
        case(GL_SAMPLER_2D):        return GPUDataType::SAMPLER_2D;
        case(GL_SAMPLER_2D_ARRAY):  return GPUDataType::SAMPLER_2D_ARRAY;
        default:                    return GPUDataType::INT;
        }
	}

	using ZeroXBridge::TextureWrapMode;

	constexpr GLenum wrapModeToGLenum(TextureWrapMode mode)
	{
		switch (mode)
		{
		case TextureWrapMode::REPEAT:			return GL_REPEAT;
		case TextureWrapMode::CLAMP_TO_EDGE:	return GL_CLAMP_TO_EDGE;
		case TextureWrapMode::CLAMP_TO_BORDER:	return GL_CLAMP_TO_BORDER;
		default:								return GL_CLAMP_TO_EDGE;
		}
	}

	using ZeroXBridge::TextureFilter;

	constexpr GLenum filterToGLenum(TextureFilter mode)
	{
		switch (mode)
		{
		case TextureFilter::NEAREST:	return GL_NEAREST;
		case TextureFilter::LINEAR:		return GL_LINEAR;
		default:						return GL_NEAREST;
		}
	}

	using ZeroXBridge::TextureFormat;

	constexpr GLenum formatToGLenum(TextureFormat format)
	{
		switch (format)
		{
		case TextureFormat::RGB:	return GL_RGB;
		case TextureFormat::RGBA:	return GL_RGBA;
		default:					return GL_RGB;
		}
	}
}

namespace renderer
{
	void initializeApiMemory(const MutableApiMemory& memory)
	{
		const auto& buffers			= memory.buffers;
		const auto& vertexArrays	= memory.vertexArrays;
		const auto& textures		= memory.textures;

		glGenBuffers(static_cast<GLsizei>(buffers.size()), buffers.data());
		glGenVertexArrays(static_cast<GLsizei>(vertexArrays.size()), vertexArrays.data());
		glGenTextures(static_cast<GLsizei>(textures.size()), textures.data());
	}

	void freeApiMemory(const ConstApiMemory& memory)
	{
		const auto& buffers			= memory.buffers;
		const auto& vertexArrays	= memory.vertexArrays;
		const auto& textures		= memory.textures;

		glDeleteTextures(static_cast<GLsizei>(textures.size()), textures.data());
		glDeleteVertexArrays(static_cast<GLsizei>(vertexArrays.size()), vertexArrays.data());
		glDeleteBuffers(static_cast<GLsizei>(buffers.size()), buffers.data());
	}

	bool uploadLiveMesh(const ConstLiveMesh& liveMesh, DrawType drawType)
	{
		MeshBuffers* const buffers = liveMesh.buffers;

		if (!buffers)
		{
			return false;
		}

		glBindBuffer(GL_ARRAY_BUFFER, buffers->vertex);
		glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, buffers->element);

		const auto& mesh = liveMesh.mesh;

		const auto& vertices = mesh.vertices;
		const auto& elements = mesh.elements;

		const GLenum usage = ::drawTypeToGLenum(drawType);
			
		glBufferData(GL_ARRAY_BUFFER, vertices.size_bytes(), vertices.data(), usage);
		glBufferData(GL_ELEMENT_ARRAY_BUFFER, elements.size_bytes(), elements.data(), usage);

		return true;
	}

	u32 createShader(ShaderType type)
	{
		return glCreateShader(::shaderTypeToGLenum(type));
	}

	bool setShaderSource(u32 shader, const char* source)
	{
		if (!source)
		{
			return false;
		}

		glShaderSource(shader, 1, &source, nullptr);

		return true;
	}

	bool isCompiled(u32 shader)
	{
		GLint compileStatus{ GL_FALSE };
		glGetShaderiv(shader, GL_COMPILE_STATUS, &compileStatus);

		return ( compileStatus == GL_TRUE );
	}

	bool compileShader(u32 shader)
	{
		glCompileShader(shader);

		return isCompiled(shader);
	}

	void freeShader(u32 shader)
	{
		glDeleteShader(shader);
	}

	u32 createShaderProgram()
	{
		return glCreateProgram();
	}

	bool attachShader(u32 program, u32 shader)
	{
		if (shader == 0)
		{
			return false;
		}

		glAttachShader(program, shader);

		return true;
	}

	bool detachShader(u32 program, u32 shader)
	{
		if (shader == 0)
		{
			return false;
		}

		glDetachShader(program, shader);

		return true;
	}

	bool isLinked(u32 program)
	{
		GLint linkStatus{ GL_FALSE };

		glGetProgramiv(program, GL_LINK_STATUS, &linkStatus);

		return ( linkStatus == GL_TRUE );
	}

	bool link(u32 program)
	{
		glLinkProgram(program);

		return isLinked(program);
	}

	void freeShaderProgram(u32 program)
	{
		GLint attachedCount{ 0 };

		glGetProgramiv(program, GL_ATTACHED_SHADERS, &attachedCount);

		if (attachedCount <= 0)
		{
			return;
		}

		const usize attachedSize = static_cast<usize>(attachedCount);

		std::vector<GLuint> shaders(attachedSize);
		glGetAttachedShaders(program, attachedCount, &attachedCount, shaders.data());

		for (GLuint shader : shaders)
		{
			detachShader(program, shader);
		}

		glDeleteProgram(program);
	}

	void getProgramMembers(u32 program, i32* attributeCount, i32* uniformCount)
	{
		GLint activeAttributeCount	{ 0 };
		GLint activeUniformCount	{ 0 };

		glGetProgramiv(program, GL_ACTIVE_ATTRIBUTES, attributeCount);
		glGetProgramiv(program, GL_ACTIVE_UNIFORMS, uniformCount);
	}

	void initializeShaderAttribute(ShaderVariable* variable, char* name, u32 program, usize index)
	{
		GLsizei nameLength	{ 0 };
		GLint count			{ 0 };
		GLenum type			{ GL_NONE };
		
		glGetActiveAttrib(
			program,
			static_cast<GLuint>(index),
			MAX_SHADER_VARIABLE_NAME_LENGTH,
			&nameLength,
			&count,
			&type,
			name);

#ifdef _DEBUG
		assert(nameLength < MAX_SHADER_VARIABLE_NAME_LENGTH);
		assert(count >= 0);
#endif
		
		variable->name		= name;
		variable->count		= static_cast<uint16_t>(count);
		variable->type		= ::glTypeToGPUType(type);
		variable->location	= glGetAttribLocation(program, name);
	}

	void initializeShaderUniform(ShaderVariable* variable, char* name, u32 program, usize index)
	{
		GLsizei nameLength	{ 0 };
		GLint count			{ 0 };
		GLenum type			{ GL_NONE };

		glGetActiveUniform(
			program,
			static_cast<GLuint>(index),
			MAX_SHADER_VARIABLE_NAME_LENGTH,
			&nameLength,
			&count,
			&type,
			name);

#ifdef _DEBUG
		assert(nameLength < MAX_SHADER_VARIABLE_NAME_LENGTH);
		assert(count >= 0);
#endif
		
		variable->name		= name;
		variable->count		= static_cast<uint16_t>(count);
		variable->type		= ::glTypeToGPUType(type);
		variable->location	= glGetUniformLocation(program, name);
	}

	bool initializeUniformBuffer(const MutableUniformBuffer& buffer, u32 id, u32 program, const char* name, const char* const* names)
	{
		const GLuint blockIndex = glGetUniformBlockIndex(program, name);

        if (blockIndex == GL_INVALID_INDEX)
        {
            return false;
        }

		GLint uniformCount{ 0 };
        glGetActiveUniformBlockiv(program, blockIndex, GL_UNIFORM_BLOCK_ACTIVE_UNIFORMS, &uniformCount);
        if (uniformCount < 0)
        {
            return false;
        }

		const usize blockCount = static_cast<usize>(uniformCount);

		const auto& blocks = buffer.blocks;
		if (blocks.size() != blockCount)
		{
			return false;
		}

		std::vector<GLuint> indices(blockCount);
		std::vector<GLint> offsets(blockCount);
		std::vector<GLint> strides(blockCount);
		std::vector<GLint> types(blockCount);

		GLuint* indexData = indices.data();

		glGetUniformIndices(program, uniformCount, names, indexData);
		glGetActiveUniformsiv(program, uniformCount, indexData, GL_UNIFORM_OFFSET, offsets.data());
		glGetActiveUniformsiv(program, uniformCount, indexData, GL_UNIFORM_SIZE, strides.data());
		glGetActiveUniformsiv(program, uniformCount, indexData, GL_UNIFORM_TYPE, types.data());

		isize totalSize{ 0 };
		for (usize i = 0; i < blockCount; ++i)
		{
			const GLsizei stride = strides[i];

			const GPUDataType blockType = glTypeToGPUType(static_cast<GLenum>(types[i]));
			const u32 strideInBytes		= static_cast<u32>(stride * getByteSize(blockType));

			blocks.data()[i] = {
				.index	= indices[i],
				.offset	= static_cast<u32>(offsets[i]),
				.stride	= strideInBytes,
				.type	= blockType
			};

			totalSize += strideInBytes;
		}

		glBindBuffer(GL_UNIFORM_BUFFER, id);
		glBufferData(GL_UNIFORM_BUFFER, totalSize, nullptr, GL_DYNAMIC_DRAW);
		glBindBuffer(GL_UNIFORM_BUFFER, 0);

		glBindBufferRange(GL_UNIFORM_BUFFER, 0, id, 0, totalSize);

		return true;
	}

	void uploadUniformBuffer(const ConstUniformBuffer& buffer, const void* const* data, u32 id)
	{
		const auto& blocks = buffer.blocks;

		glBindBuffer(GL_UNIFORM_BUFFER, id);

        for (size_t i = 0; i < blocks.size(); ++i)
        {
            const UniformBlock* block = blocks.data() + i;

            glBufferSubData(
				GL_UNIFORM_BUFFER,
				block->offset,
				static_cast<GLsizeiptr>(block->stride),
				data[i]);
        }

        glBindBuffer(GL_UNIFORM_BUFFER, 0);
	}

	void setTextureParameters(u32 target, u32 id, TextureWrapMode wrapModeS, TextureWrapMode wrapModeT, TextureFilter minFilter, TextureFilter magFilter, bool unbind /* = false */)
	{
		const GLenum targetEnum = static_cast<GLenum>(target);

		glBindTexture(targetEnum, id);

		glTexParameteri(targetEnum, GL_TEXTURE_WRAP_S, ::wrapModeToGLenum(wrapModeS));
		glTexParameteri(targetEnum, GL_TEXTURE_WRAP_T, ::wrapModeToGLenum(wrapModeT));
		glTexParameteri(targetEnum, GL_TEXTURE_MIN_FILTER, ::filterToGLenum(minFilter));
		glTexParameteri(targetEnum, GL_TEXTURE_MAG_FILTER, ::filterToGLenum(magFilter));

		// TODO(Karim): Investigate when exactly this needs to be done

		if (unbind)
		{
			glBindTexture(targetEnum, 0);
		}
	}

	bool uploadTexture(u32 target, u32 id, const Texture& texture, const u8* imageData)
	{
		const u32 width		= texture.width;
		const u32 height	= texture.height;

		if (!imageData || width == 0 || height == 0)
		{
			return false;
		}

		setTextureParameters(target, id, texture.wrapModeS, texture.wrapModeT, texture.minFilter, texture.magFilter);

		const GLenum format = ::formatToGLenum(texture.format);

		glTexImage2D(
			GL_TEXTURE_2D, 0, format, static_cast<GLsizei>(width), static_cast<GLsizei>(height),
			0, format, GL_UNSIGNED_BYTE, imageData);

		return true;
	}

	bool uploadTextureArray(u32 id, const Texture& texture, usize count, const u8* const* imageData)
	{
		if (id == 0 || !imageData)
		{
			return false;
		}

		setTextureParameters(
			static_cast<u32>(GL_TEXTURE_2D_ARRAY),
			id,
			texture.wrapModeS,
			texture.wrapModeT,
			texture.minFilter,
			texture.magFilter);

		const u32 width		= texture.width;
		const u32 height	= texture.height;

		if (width == 0 || height == 0)
		{
			return false;
		}

		glTexStorage3D(GL_TEXTURE_2D_ARRAY, 1, GL_RGBA8, width, height, static_cast<GLsizei>(count));

		const ZeroXBridge::TextureFormat format = texture.format;

		for (size_t i = 0; i < count; ++i)
		{
			glTexSubImage3D(
				GL_TEXTURE_2D_ARRAY, 0,
				0, 0, i,
				width, height, 1,
				::formatToGLenum(format), GL_UNSIGNED_BYTE, imageData[i]);
		}

		return true;
	}

	void configureFrameBuffer()
	{
		glDepthFunc(GL_LEQUAL);
		glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

		glEnable(GL_DEPTH_TEST);
		glEnable(GL_CULL_FACE);
		glEnable(GL_BLEND);

		// Hot pink!
		glClearColor(1.0f, 0.4118f, 0.7059f, 1.0f);
	}

	void setVertexLayout(const EntityBindings* bindings, const MeshBuffers* buffers, u32 program, u32 vertexArray)
	{
		glUseProgram(program);
		glBindVertexArray(vertexArray);

		glBindBuffer(GL_ARRAY_BUFFER, buffers->vertex);
		glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, buffers->element);

		const ShaderVariable* positionAttribute = bindings->positionAttribute;
		const ShaderVariable* colorAttribute	= bindings->colorAttribute;
		const ShaderVariable* uvAttribute		= bindings->uvAttribute;

		glEnableVertexAttribArray(positionAttribute->location);
		glVertexAttribPointer(positionAttribute->location, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), nullptr);

		glEnableVertexAttribArray(colorAttribute->location);
		glVertexAttribPointer(colorAttribute->location, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (const void*)(sizeof(glm::vec3)));

		glEnableVertexAttribArray(uvAttribute->location);
		glVertexAttribPointer(uvAttribute->location, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (const void*)(2 * sizeof(glm::vec3)));
	}

	void clearFrameBuffer()
	{
		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	}

	void renderEntity2D(const ZeroXBridge::RenderEntity2D* entity, const EntityBindings* bindings, const glm::vec2& pixelsPerUnit, usize elementCount, DrawMode drawMode)
	{
		glm::mat4 model = ZeroXBridge::transform(entity->transform);

		glm::vec4& position = model[3];

		position.x = glm::round(position.x * pixelsPerUnit.x) / pixelsPerUnit.x;
		position.y = glm::round(position.y * pixelsPerUnit.y) / pixelsPerUnit.y;

		const ShaderVariable* const modelUniform = bindings->modelUniform;
		glUniformMatrix4fv(modelUniform->location, modelUniform->count, GL_FALSE, glm::value_ptr(model));

		const Material& material = entity->material;
		
		const ShaderVariable* colorUniform = bindings->colorUniform;
		glUniform4fv(colorUniform->location, static_cast<GLsizei>(colorUniform->count), glm::value_ptr(material.color));

		const ShaderVariable* uvUniform = bindings->uvUniform;
		glUniform2fv(uvUniform->location, static_cast<GLsizei>(uvUniform->count), glm::value_ptr(material.uvScale));

		const ShaderVariable* tileSizeUniform	= bindings->tileSizeUniform;
		const glm::u64vec2& tileSize			= material.tileSize;

		glUniform2ui(bindings->tileSizeUniform->location, static_cast<GLuint>(tileSize.x), static_cast<GLuint>(tileSize.y));
		glUniform1ui(bindings->layerUniform->location, entity->layer);

		glDrawElements(::drawModeToGLenum(drawMode), static_cast<GLsizei>(elementCount), GL_UNSIGNED_INT, nullptr);
	}

	void renderBatch2D(const ConstBatchView2D& view, const EntityBindings* bindings, const BatchData* data, const glm::vec2& pixelsPerUnit)
	{
		glUseProgram(data->program);
		glBindVertexArray(data->vertexArray);

		const auto& entities = view.entities;

		for (usize i = 0; i < entities.size(); ++i)
		{
			renderEntity2D(entities.data() + i, bindings, pixelsPerUnit, data->elementCount, data->drawMode);
		}
	}

	void initializeRenderBuffer(RenderBuffer* buffer)
	{
		glGenTextures(1, &buffer->texture);
		glGenFramebuffers(1, &buffer->frameBuffer);
	}

	void bindRenderBuffer(const RenderBuffer* buffer)
	{
		glBindFramebuffer(GL_FRAMEBUFFER, buffer->frameBuffer);
		glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, buffer->texture, 0);
		glBindFramebuffer(GL_FRAMEBUFFER, 0);
	}

	void freeRenderBuffer(const RenderBuffer* buffer)
	{
		glDeleteFramebuffers(1, &buffer->frameBuffer);
		glDeleteTextures(1, &buffer->texture);
	}
}