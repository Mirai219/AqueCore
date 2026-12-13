#include "AqueCore/Renderer/OpenGL/OpenGLTexture.h"
#include "AqueCore/Log.h"

#include <glad/glad.h>

#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>

namespace AQC
{
	static void SetTextureParameters()
	{
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
	}

	OpenGLTexture2D::OpenGLTexture2D(uint32_t width, uint32_t height)
		: m_Width(width), m_Height(height)
	{
		glGenTextures(1, &m_RendererID);
		glBindTexture(GL_TEXTURE_2D, m_RendererID);
		glTexImage2D(
			GL_TEXTURE_2D,
			0,
			GL_RGBA8,
			static_cast<GLsizei>(width),
			static_cast<GLsizei>(height),
			0,
			GL_RGBA,
			GL_UNSIGNED_BYTE,
			nullptr
		);
		SetTextureParameters();
	}

	OpenGLTexture2D::OpenGLTexture2D(const std::string& path)
		: m_Path(path)
	{
		stbi_set_flip_vertically_on_load(1);

		int width = 0;
		int height = 0;
		int channels = 0;
		stbi_uc* data = stbi_load(path.c_str(), &width, &height, &channels, 4);

		if (!data)
		{
			AQC_CORE_ERROR("Failed to load texture '{0}': {1}", path, stbi_failure_reason());
			m_Width = 1;
			m_Height = 1;

			const unsigned char magenta[4] = { 255, 0, 255, 255 };
			glGenTextures(1, &m_RendererID);
			glBindTexture(GL_TEXTURE_2D, m_RendererID);
			glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, 1, 1, 0, GL_RGBA, GL_UNSIGNED_BYTE, magenta);
			SetTextureParameters();
			return;
		}

		m_Width = static_cast<uint32_t>(width);
		m_Height = static_cast<uint32_t>(height);

		glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
		glGenTextures(1, &m_RendererID);
		glBindTexture(GL_TEXTURE_2D, m_RendererID);
		glTexImage2D(
			GL_TEXTURE_2D,
			0,
			GL_RGBA8,
			width,
			height,
			0,
			GL_RGBA,
			GL_UNSIGNED_BYTE,
			data
		);
		SetTextureParameters();
		stbi_image_free(data);

		AQC_CORE_INFO("Loaded texture '{0}' ({1}x{2}, {3} channels)", path, width, height, channels);
	}

	OpenGLTexture2D::~OpenGLTexture2D()
	{
		glDeleteTextures(1, &m_RendererID);
	}

	void OpenGLTexture2D::Bind(uint32_t slot) const
	{
		glActiveTexture(GL_TEXTURE0 + slot);
		glBindTexture(GL_TEXTURE_2D, m_RendererID);
	}

	void OpenGLTexture2D::SetData(const void* data, uint32_t size)
	{
		const uint32_t bytesPerPixel = 4;
		const uint32_t expectedSize = m_Width * m_Height * bytesPerPixel;
		if (size != expectedSize)
		{
			AQC_CORE_ERROR(
				"Texture2D::SetData size mismatch for '{0}': got {1}, expected {2}",
				m_Path,
				size,
				expectedSize
			);
			return;
		}

		glBindTexture(GL_TEXTURE_2D, m_RendererID);
		glTexSubImage2D(
			GL_TEXTURE_2D,
			0,
			0,
			0,
			static_cast<GLsizei>(m_Width),
			static_cast<GLsizei>(m_Height),
			GL_RGBA,
			GL_UNSIGNED_BYTE,
			data
		);
	}

	void OpenGLTexture2D::SetSubData(int x, int y, int width, int height, const void* data)
	{
		if (!data)
		{
			AQC_CORE_ERROR("Texture2D::SetSubData received null data");
			return;
		}

		if (x < 0 || y < 0 || width <= 0 || height <= 0 ||
			x + width > static_cast<int>(m_Width) ||
			y + height > static_cast<int>(m_Height))
		{
			AQC_CORE_ERROR(
				"Texture2D::SetSubData region out of bounds: ({0},{1}) {2}x{3}, texture {4}x{5}",
				x,
				y,
				width,
				height,
				m_Width,
				m_Height
			);
			return;
		}

		glBindTexture(GL_TEXTURE_2D, m_RendererID);
		glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
		glTexSubImage2D(
			GL_TEXTURE_2D,
			0,
			x,
			y,
			width,
			height,
			GL_RGBA,
			GL_UNSIGNED_BYTE,
			data
		);
	}

	Ref<Texture2D> Texture2D::Create(uint32_t width, uint32_t height)
	{
		return std::make_shared<OpenGLTexture2D>(width, height);
	}

	Ref<Texture2D> Texture2D::Create(const std::string& path)
	{
		return std::make_shared<OpenGLTexture2D>(path);
	}
}
