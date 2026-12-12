#include <glad/gl.h>

#include "mesh_buffers.h"
#include "renderer.h"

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
}

namespace renderer
{
	void initializeApiMemory(const ApiMemory& memory)
	{
		const auto& buffers			= memory.buffers;
		const auto& vertexArrays	= memory.vertexArrays;
		const auto& textures		= memory.textures;

		glGenBuffers(static_cast<GLsizei>(buffers.size()), buffers.data());
		glGenVertexArrays(static_cast<GLsizei>(vertexArrays.size()), vertexArrays.data());
		glGenTextures(static_cast<GLsizei>(textures.size()), textures.data());
	}

	void freeApiMemory(const ApiMemory& memory)
	{
		const auto& buffers			= memory.buffers;
		const auto& vertexArrays	= memory.vertexArrays;
		const auto& textures		= memory.textures;

		glDeleteTextures(static_cast<GLsizei>(textures.size()), textures.data());
		glDeleteVertexArrays(static_cast<GLsizei>(vertexArrays.size()), vertexArrays.data());
		glDeleteBuffers(static_cast<GLsizei>(buffers.size()), buffers.data());
	}

	bool uploadLiveMesh(const ConstLiveMesh& liveMesh)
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

		glBufferData(GL_ARRAY_BUFFER, vertices.size_bytes(), vertices.data(), GL_STATIC_DRAW);
		glBufferData(GL_ELEMENT_ARRAY_BUFFER, elements.size_bytes(), elements.data(), GL_STATIC_DRAW);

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

	bool loadShader(u32 shader, const char* source)
	{
		if (!setShaderSource(shader, source))
		{
			return false;
		}

		return compileShader(shader);
	}

	void freeShader(u32 shader)
	{
		glDeleteShader(shader);
	}
}