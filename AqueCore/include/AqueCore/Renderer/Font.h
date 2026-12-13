#pragma once

#include "AqueCore/Core.h"
#include "AqueCore/Renderer/Texture.h"

#include <glm/glm.hpp>

#include <cstddef>
#include <cstdint>
#include <memory>
#include <string>

namespace AQC
{
	struct Glyph
	{
		glm::vec2 UVMin{ 0.0f };
		glm::vec2 UVMax{ 0.0f };
		glm::vec2 Size{ 0.0f };
		glm::vec2 Bearing{ 0.0f };
		float Advance = 0.0f;
		bool Valid = false;
	};

	class Font
	{
	public:
		static Ref<Font> Create(const std::string& path, float pixelHeight);
		~Font();

		Font(const Font&) = delete;
		Font& operator=(const Font&) = delete;

		Glyph GetGlyph(uint32_t codepoint);
		glm::vec2 MeasureText(const std::string& text, float scale = 1.0f);

		float GetPixelHeight() const;
		float GetAscent() const;
		float GetDescent() const;
		float GetLineGap() const;
		std::size_t GetGlyphCount() const;
		const std::string& GetPath() const;

		const Ref<Texture2D>& GetAtlas() const;

	private:
		explicit Font(const std::string& path, float pixelHeight);

		struct Impl;
		std::unique_ptr<Impl> m_Impl;
	};
}
