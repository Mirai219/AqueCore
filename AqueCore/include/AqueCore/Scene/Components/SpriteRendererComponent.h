#pragma once

#include "AqueCore/Renderer/Texture.h"

#include <glm/glm.hpp>

namespace AQC
{
	struct SpriteRendererComponent
	{
		Ref<Texture2D> Texture;
		glm::vec2 Size{ 1.0f };
		glm::vec4 Color{ 1.0f };
		float Tiling = 1.0f;
		int SortingOrder = 0;
	};
}
