#pragma once

#include <glm/glm.hpp>

namespace AQC
{
	struct TransformComponent
	{
		glm::vec3 Translation{ 0.0f };
		glm::vec3 Rotation{ 0.0f };
		glm::vec3 Scale{ 1.0f };
	};
}
