#pragma once

#include "AqueCore/Renderer/Font.h"

#include <glm/glm.hpp>

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

namespace AQC
{
	struct TextGlyph
	{
		uint32_t Codepoint = 0;
		Glyph GlyphData;
		// Top-left corner of the glyph quad in layout space, with y growing down.
		glm::vec2 Position{ 0.0f };
	};

	struct TextLine
	{
		std::size_t FirstGlyph = 0;
		std::size_t GlyphCount = 0;
		float Width = 0.0f;
	};

	class TextLayout
	{
	public:
		TextLayout(
			const Ref<Font>& font,
			const std::string& text,
			float maxWidth,
			float scale = 1.0f,
			float lineSpacing = 0.0f
		);

		const std::vector<TextGlyph>& GetGlyphs() const { return m_Glyphs; }
		const std::vector<TextLine>& GetLines() const { return m_Lines; }

		glm::vec2 GetSize() const { return m_Size; }
		float GetLineHeight() const { return m_LineHeight; }
		float GetScale() const { return m_Scale; }
		const Ref<Font>& GetFont() const { return m_Font; }
		std::size_t GetGlyphCount() const { return m_Glyphs.size(); }
		bool IsEmpty() const { return m_Lines.empty(); }

	private:
		Ref<Font> m_Font;
		std::vector<TextGlyph> m_Glyphs;
		std::vector<TextLine> m_Lines;
		glm::vec2 m_Size{ 0.0f };
		float m_LineHeight = 0.0f;
		float m_Scale = 1.0f;
	};
}
