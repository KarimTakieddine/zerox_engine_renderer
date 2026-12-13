#include <cassert>
#include <vector>

#include <glad/gl.h>

#include "mesh_buffers.h"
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
			MAX_VARIABLE_NAME_LENGTH,
			&nameLength,
			&count,
			&type,
			name);

#ifdef _DEBUG
		assert(nameLength < MAX_VARIABLE_NAME_LENGTH);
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
			MAX_VARIABLE_NAME_LENGTH,
			&nameLength,
			&count,
			&type,
			name);

#ifdef _DEBUG
		assert(nameLength < MAX_VARIABLE_NAME_LENGTH);
		assert(count >= 0);
#endif
		
		variable->name		= name;
		variable->count		= static_cast<uint16_t>(count);
		variable->type		= ::glTypeToGPUType(type);
		variable->location	= glGetUniformLocation(program, name);
	}
}