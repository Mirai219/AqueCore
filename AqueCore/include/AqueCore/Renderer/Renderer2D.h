#pragma once

#include "AqueCore/Core.h"
#include "AqueCore/Renderer/Camera.h"
#include "AqueCore/Renderer/Font.h"
#include "AqueCore/Renderer/Sprite.h"
#include "AqueCore/Renderer/TextLayout.h"
#include "AqueCore/Renderer/Texture.h"

#include <glm/glm.hpp>

#include <cstdint>
#include <string>

namespace AQC
{
	class Renderer2D
	{
	public:
		struct Statistics
		{
			uint32_t DrawCalls = 0;
			uint32_t QuadCount = 0;
		};

		static void Init();
		static void Shutdown();

		static void BeginScene(const Camera& camera);
		static void EndScene();

		static void DrawQuad(const glm::vec2& position, const glm::vec2& size, const glm::vec4& color);
		static void DrawQuad(
			const glm::vec2& position,
			const glm::vec2& size,
			const Ref<Texture2D>& texture,
			const glm::vec4& tint = glm::vec4(1.0f),
			float tiling = 1.0f
		);
		static void DrawQuad(const glm::mat4& transform, const glm::vec4& color);
		static void DrawQuad(
			const glm::mat4& transform,
			const Ref<Texture2D>& texture,
			const glm::vec4& tint = glm::vec4(1.0f),
			float tiling = 1.0f
		);
		static void DrawSprite(const Sprite& sprite);
		static void DrawString(
			const Ref<Font>& font,
			const std::string& text,
			const glm::vec2& position,
			const glm::vec4& color = glm::vec4(1.0f),
			float scale = 1.0f
		);
		static void DrawTextLayout(
			const TextLayout& layout,
			const glm::vec2& position,
			const glm::vec4& color = glm::vec4(1.0f)
		);
		static glm::vec2 MeasureText(
			const Ref<Font>& font,
			const std::string& text,
			float scale = 1.0f
		);

		static void ResetStats();
		static const Statistics& GetStats();

	private:
		static void DrawQuadInternal(
			const glm::mat4& transform,
			const Ref<Texture2D>& texture,
			const glm::vec4& tint,
			float tiling,
			const glm::vec2& uvMin,
			const glm::vec2& uvMax
		);
		static void SubmitTextQuad(
			const glm::vec2& min,
			const glm::vec2& max,
			const glm::vec2& uvMin,
			const glm::vec2& uvMax,
			const glm::vec4& color,
			const Ref<Texture2D>& atlas
		);
		static void FlushText();
	};
}
