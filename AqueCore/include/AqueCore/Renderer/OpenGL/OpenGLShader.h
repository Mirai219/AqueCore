#pragma once

#include "AqueCore/Renderer/Shader.h"

#include <unordered_map>

namespace AQC
{
	class OpenGLShader : public Shader
	{
	public:
		OpenGLShader(const std::string& vertexSrc, const std::string& fragmentSrc);
		virtual ~OpenGLShader();

		void Bind() const override;
		void Unbind() const override;

		void SetInt(const std::string& name, int value) override;
		void SetFloat(const std::string& name, float value) override;
		void SetFloat2(const std::string& name, float x, float y) override;
		void SetFloat4(const std::string& name, float x, float y, float z, float w) override;
		void SetMat4(const std::string& name, const float* value) override;

	private:
		int GetUniformLocation(const std::string& name);

	private:
		uint32_t m_RendererID = 0;
		std::unordered_map<std::string, int> m_UniformLocations;
	};
}
