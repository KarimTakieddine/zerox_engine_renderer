#include <glad/gl.h>

#include "mesh_buffers.h"
#include "renderer.h"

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
		glDeleteVertexArrays(static_cast<GLsizei>(textures.size()), textures.data());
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
}