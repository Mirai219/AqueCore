#pragma once

#include "AqueCore/Renderer/Font.h"

#include <glm/glm.hpp>

#include <string>

namespace AQC
{
	struct TextComponent
	{
		Ref<Font> Font;
		std::string Text;
		glm::vec4 Color{ 1.0f };
		float Scale = 1.0f;
		float MaxWidth = 1500.0f;
		float LineSpacing = 8.0f;
		int SortingOrder = 10;
	};
}
