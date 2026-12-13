#include "AqueCore/Renderer/TextLayout.h"

#include "AqueCore/Utils/UTF8.h"

#include <algorithm>
#include <cmath>

namespace AQC
{
	namespace
	{
		bool IsSpace(uint32_t codepoint)
		{
			return codepoint == ' ' || codepoint == '\t' || codepoint == 0x3000;
		}

		bool IsAsciiAlnum(uint32_t codepoint)
		{
			return (codepoint >= '0' && codepoint <= '9') ||
				(codepoint >= 'A' && codepoint <= 'Z') ||
				(codepoint >= 'a' && codepoint <= 'z');
		}

		bool IsCJK(uint32_t codepoint)
		{
			return (codepoint >= 0x2E80 && codepoint <= 0x2FFF) ||
				(codepoint >= 0x3000 && codepoint <= 0x303F) ||
				(codepoint >= 0x3040 && codepoint <= 0x30FF) ||
				(codepoint >= 0x3400 && codepoint <= 0x4DBF) ||
				(codepoint >= 0x4E00 && codepoint <= 0x9FFF) ||
				(codepoint >= 0xAC00 && codepoint <= 0xD7AF) ||
				(codepoint >= 0xF900 && codepoint <= 0xFAFF) ||
				(codepoint >= 0xFF00 && codepoint <= 0xFFEF);
		}

		bool IsOpeningPunctuation(uint32_t codepoint)
		{
			switch (codepoint)
			{
			case '(': case '[': case '{':
			case 0xFF08:
			case 0x3008: case 0x300A: case 0x300C:
			case 0x300E: case 0x3010: case 0x3014:
			case 0x2018: case 0x201C:
				return true;
			default:
				return false;
			}
		}

		bool IsClosingPunctuation(uint32_t codepoint)
		{
			switch (codepoint)
			{
			case ',': case '.': case '!': case '?': case ';': case ':':
			case ')': case ']': case '}':
			case 0xFF09:
			case 0x3001: case 0x3002:
			case 0x3009: case 0x300B: case 0x300D:
			case 0x300F: case 0x3011: case 0x3015:
			case 0x2019: case 0x201D:
			case 0xFF0C: case 0xFF0E: case 0xFF01: case 0xFF1F:
			case 0xFF1B: case 0xFF1A:
				return true;
			default:
				return false;
			}
		}

		struct CodepointInfo
		{
			uint32_t Codepoint = 0;
			Glyph GlyphData;
			bool BreakBefore = false;
		};
	}

	TextLayout::TextLayout(
		const Ref<Font>& font,
		const std::string& text,
		float maxWidth,
		float scale,
		float lineSpacing
	)
		: m_Font(font),
		  m_Scale(scale)
	{
		if (!font || text.empty() || scale <= 0.0f)
			return;

		const float ascent = font->GetAscent() * scale;
		m_LineHeight = (font->GetAscent() - font->GetDescent() + font->GetLineGap() + lineSpacing) * scale;
		if (m_LineHeight <= 0.0f)
			m_LineHeight = font->GetPixelHeight() * scale;

		const std::vector<uint32_t> codepoints = UTF8::Decode(text);
		std::vector<CodepointInfo> infos;
		infos.reserve(codepoints.size());

		uint32_t previous = 0;
		bool hasPrevious = false;
		bool previousWasNewline = true;

		for (uint32_t codepoint : codepoints)
		{
			if (codepoint == '\r')
				continue;

			CodepointInfo info;
			info.Codepoint = codepoint;
			info.GlyphData = font->GetGlyph(codepoint);

			if (codepoint == '\n')
			{
				info.BreakBefore = false;
				infos.push_back(info);
				previous = codepoint;
				hasPrevious = true;
				previousWasNewline = true;
				continue;
			}

			if (!hasPrevious || previousWasNewline)
			{
				info.BreakBefore = false;
			}
			else if (IsSpace(codepoint))
			{
				info.BreakBefore = false;
			}
			else if (IsSpace(previous))
			{
				info.BreakBefore = true;
			}
			else if (IsClosingPunctuation(codepoint))
			{
				info.BreakBefore = false;
			}
			else if (IsOpeningPunctuation(previous))
			{
				info.BreakBefore = false;
			}
			else if (IsCJK(codepoint) || IsCJK(previous))
			{
				info.BreakBefore = true;
			}
			else if (IsAsciiAlnum(codepoint) && IsAsciiAlnum(previous))
			{
				info.BreakBefore = false;
			}
			else
			{
				info.BreakBefore = true;
			}

			infos.push_back(info);
			previous = codepoint;
			hasPrevious = true;
			previousWasNewline = false;
		}

		std::size_t lineStart = 0;
		std::size_t lineIndex = 0;

		while (lineStart < infos.size())
		{
			if (infos[lineStart].Codepoint == '\n')
			{
				m_Lines.push_back({ m_Glyphs.size(), 0, 0.0f });
				++lineStart;
				++lineIndex;
				continue;
			}

			while (lineStart < infos.size() && IsSpace(infos[lineStart].Codepoint))
				++lineStart;

			if (lineStart >= infos.size())
				break;

			std::size_t lineEnd = lineStart;
			std::size_t lastBreak = lineStart;
			float penX = 0.0f;
			bool hitNewline = false;

			for (std::size_t i = lineStart; i < infos.size(); ++i)
			{
				if (infos[i].Codepoint == '\n')
				{
					lineEnd = i;
					hitNewline = true;
					break;
				}

				if (i > lineStart && infos[i].BreakBefore)
					lastBreak = i;

				const float advance = infos[i].GlyphData.Advance * scale;
				if (maxWidth > 0.0f && penX + advance > maxWidth && i > lineStart)
				{
					std::size_t breakIndex = lastBreak > lineStart ? lastBreak : i;
					if (breakIndex == i && IsClosingPunctuation(infos[i].Codepoint))
						breakIndex = i + 1;

					lineEnd = std::min(breakIndex, infos.size());
					break;
				}

				penX += advance;
				lineEnd = i + 1;
			}

			if (lineEnd <= lineStart)
				lineEnd = std::min(lineStart + 1, infos.size());

			const float baseline = static_cast<float>(lineIndex) * m_LineHeight + ascent;
			const std::size_t firstGlyph = m_Glyphs.size();
			float lineWidth = 0.0f;

			for (std::size_t i = lineStart; i < lineEnd; ++i)
			{
				if (infos[i].Codepoint == '\n')
					continue;

				const Glyph& glyph = infos[i].GlyphData;
				if (glyph.Valid)
				{
					TextGlyph textGlyph;
					textGlyph.Codepoint = infos[i].Codepoint;
					textGlyph.GlyphData = glyph;
					textGlyph.Position = glm::vec2(
						lineWidth + glyph.Bearing.x * scale,
						baseline - glyph.Bearing.y * scale
					);
					m_Glyphs.push_back(textGlyph);
				}

				lineWidth += glyph.Advance * scale;
			}

			m_Lines.push_back({ firstGlyph, m_Glyphs.size() - firstGlyph, lineWidth });
			m_Size.x = std::max(m_Size.x, lineWidth);
			++lineIndex;

			lineStart = lineEnd;
			if (hitNewline)
				++lineStart;
		}

		m_Size.y = static_cast<float>(m_Lines.size()) * m_LineHeight;
	}
}
