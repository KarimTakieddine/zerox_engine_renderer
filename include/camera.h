#pragma once

#include <glm/mat4x4.hpp>

namespace renderer
{
	struct alignas(16) Camera
	{
		glm::mat4 view;
		glm::mat4 projection;
		glm::mat4 transform;
	};
}
