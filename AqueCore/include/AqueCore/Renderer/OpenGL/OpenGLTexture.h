#pragma once

#include "AqueCore/Renderer/Texture.h"

namespace AQC
{
	class OpenGLTexture2D : public Texture2D
	{
	public:
		OpenGLTexture2D(uint32_t width, uint32_t height);
		OpenGLTexture2D(const std::string& path);
		virtual ~OpenGLTexture2D();

		uint32_t GetWidth() const override { return m_Width; }
		uint32_t GetHeight() const override { return m_Height; }
		uint32_t GetRendererID() const override { return m_RendererID; }
		const std::string& GetPath() const override { return m_Path; }

		void Bind(uint32_t slot = 0) const override;
		void SetData(const void* data, uint32_t size) override;
		void SetSubData(int x, int y, int width, int height, const void* data) override;

	private:
		std::string m_Path;
		uint32_t m_Width = 0;
		uint32_t m_Height = 0;
		uint32_t m_RendererID = 0;
	};
}
