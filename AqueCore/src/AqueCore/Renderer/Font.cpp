#include "AqueCore/Renderer/Font.h"

#include "AqueCore/Log.h"
#include "AqueCore/Utils/UTF8.h"

#include <ft2build.h>
#include FT_FREETYPE_H

#include <algorithm>
#include <cstddef>
#include <unordered_map>
#include <vector>

namespace AQC
{
	struct Font::Impl
	{
		FT_Library Library = nullptr;
		FT_Face Face = nullptr;
		Ref<Texture2D> Atlas;
		std::string Path;

		uint32_t AtlasWidth = 1024;
		uint32_t AtlasHeight = 1024;
		int PenX = 1;
		int PenY = 1;
		int RowHeight = 0;

		float PixelHeight = 0.0f;
		float Ascent = 0.0f;
		float Descent = 0.0f;
		float LineGap = 0.0f;

		bool Valid = false;
		std::unordered_map<uint32_t, Glyph> Glyphs;

		~Impl()
		{
			if (Face)
				FT_Done_Face(Face);
			if (Library)
				FT_Done_FreeType(Library);
		}
	};

	Font::Font(const std::string& path, float pixelHeight)
		: m_Impl(std::make_unique<Impl>())
	{
		m_Impl->PixelHeight = pixelHeight;
		m_Impl->Path = path;

		FT_Error error = FT_Init_FreeType(&m_Impl->Library);
		if (error)
		{
			AQC_CORE_ERROR("Failed to initialize FreeType (error {0})", error);
			return;
		}

		error = FT_New_Face(m_Impl->Library, path.c_str(), 0, &m_Impl->Face);
		if (error)
		{
			AQC_CORE_ERROR("Failed to load font '{0}' (FreeType error {1})", path, error);
			return;
		}

		error = FT_Set_Pixel_Sizes(m_Impl->Face, 0, static_cast<FT_UInt>(pixelHeight));
		if (error)
		{
			AQC_CORE_ERROR("Failed to set font size for '{0}' (FreeType error {1})", path, error);
			return;
		}

		const FT_Size_Metrics& metrics = m_Impl->Face->size->metrics;
		m_Impl->Ascent = static_cast<float>(metrics.ascender) / 64.0f;
		m_Impl->Descent = static_cast<float>(metrics.descender) / 64.0f;
		m_Impl->LineGap = static_cast<float>(metrics.height - (metrics.ascender - metrics.descender)) / 64.0f;

		m_Impl->Atlas = Texture2D::Create(m_Impl->AtlasWidth, m_Impl->AtlasHeight);
		m_Impl->Valid = true;

		AQC_CORE_INFO(
			"Loaded font '{0}': height={1}, ascent={2}, descent={3}, lineGap={4}",
			path,
			m_Impl->PixelHeight,
			m_Impl->Ascent,
			m_Impl->Descent,
			m_Impl->LineGap
		);
	}

	Font::~Font() = default;

	Ref<Font> Font::Create(const std::string& path, float pixelHeight)
	{
		if (pixelHeight <= 0.0f)
		{
			AQC_CORE_ERROR("Font pixel height must be positive (got {0})", pixelHeight);
			return nullptr;
		}

		Ref<Font> font(new Font(path, pixelHeight));
		if (!font->m_Impl || !font->m_Impl->Valid)
			return nullptr;

		return font;
	}

	Glyph Font::GetGlyph(uint32_t codepoint)
	{
		auto it = m_Impl->Glyphs.find(codepoint);
		if (it != m_Impl->Glyphs.end())
			return it->second;

		Glyph glyph;
		if (!m_Impl->Face)
			return glyph;

		const FT_Error error = FT_Load_Char(m_Impl->Face, codepoint, FT_LOAD_RENDER);
		if (error)
		{
			AQC_CORE_WARN("Failed to render glyph U+{0:04X} (FreeType error {1})", codepoint, error);
			m_Impl->Glyphs[codepoint] = glyph;
			return glyph;
		}

		FT_GlyphSlot slot = m_Impl->Face->glyph;
		FT_Bitmap& bitmap = slot->bitmap;

		glyph.Advance = static_cast<float>(slot->advance.x) / 64.0f;
		glyph.Bearing = glm::vec2(
			static_cast<float>(slot->bitmap_left),
			static_cast<float>(slot->bitmap_top)
		);
		glyph.Size = glm::vec2(
			static_cast<float>(bitmap.width),
			static_cast<float>(bitmap.rows)
		);

		if (bitmap.width == 0 || bitmap.rows == 0)
		{
			glyph.Valid = true;
			m_Impl->Glyphs[codepoint] = glyph;
			return glyph;
		}

		if (bitmap.pixel_mode != FT_PIXEL_MODE_GRAY)
		{
			AQC_CORE_ERROR("Unsupported glyph bitmap format for U+{0:04X}", codepoint);
			m_Impl->Glyphs[codepoint] = glyph;
			return glyph;
		}

		const int width = static_cast<int>(bitmap.width);
		const int height = static_cast<int>(bitmap.rows);

		if (m_Impl->PenX + width + 1 > static_cast<int>(m_Impl->AtlasWidth))
		{
			m_Impl->PenX = 1;
			m_Impl->PenY += m_Impl->RowHeight + 1;
			m_Impl->RowHeight = 0;
		}

		if (m_Impl->PenY + height + 1 > static_cast<int>(m_Impl->AtlasHeight))
		{
			AQC_CORE_ERROR("Font atlas is full while adding U+{0:04X}", codepoint);
			m_Impl->Glyphs[codepoint] = glyph;
			return glyph;
		}

		const int x = m_Impl->PenX;
		const int y = m_Impl->PenY;

		std::vector<unsigned char> pixels(static_cast<size_t>(width) * height * 4);
		for (int row = 0; row < height; ++row)
		{
			const unsigned char* source = bitmap.buffer + static_cast<ptrdiff_t>(row) * bitmap.pitch;
			for (int column = 0; column < width; ++column)
			{
				unsigned char* destination = &pixels[(static_cast<size_t>(row) * width + column) * 4];
				destination[0] = 255;
				destination[1] = 255;
				destination[2] = 255;
				destination[3] = source[column];
			}
		}

		m_Impl->Atlas->SetSubData(x, y, width, height, pixels.data());

		glyph.UVMin = glm::vec2(
			static_cast<float>(x) / m_Impl->AtlasWidth,
			static_cast<float>(y + height) / m_Impl->AtlasHeight
		);
		glyph.UVMax = glm::vec2(
			static_cast<float>(x + width) / m_Impl->AtlasWidth,
			static_cast<float>(y) / m_Impl->AtlasHeight
		);
		glyph.Valid = true;

		m_Impl->Glyphs[codepoint] = glyph;
		m_Impl->PenX += width + 1;
		m_Impl->RowHeight = std::max(m_Impl->RowHeight, height);

		return glyph;
	}

	glm::vec2 Font::MeasureText(const std::string& text, float scale)
	{
		float width = 0.0f;
		for (uint32_t codepoint : UTF8::Decode(text))
			width += GetGlyph(codepoint).Advance * scale;

		return glm::vec2(width, (m_Impl->Ascent - m_Impl->Descent) * scale);
	}

	float Font::GetPixelHeight() const
	{
		return m_Impl->PixelHeight;
	}

	float Font::GetAscent() const
	{
		return m_Impl->Ascent;
	}

	float Font::GetDescent() const
	{
		return m_Impl->Descent;
	}

	float Font::GetLineGap() const
	{
		return m_Impl->LineGap;
	}

	std::size_t Font::GetGlyphCount() const
	{
		return m_Impl->Glyphs.size();
	}

	const std::string& Font::GetPath() const
	{
		static const std::string empty;
		return m_Impl ? m_Impl->Path : empty;
	}

	const Ref<Texture2D>& Font::GetAtlas() const
	{
		return m_Impl->Atlas;
	}
}
