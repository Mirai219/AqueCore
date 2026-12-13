#include "AqueCore/Renderer/OpenGL/OpenGLShader.h"
#include "AqueCore/Log.h"

#include <glad/glad.h>
#include <vector>

namespace AQC
{
	static uint32_t CompileShader(uint32_t type, const std::string& source)
	{
		uint32_t shader = glCreateShader(type);
		const char* sourceCStr = source.c_str();
		glShaderSource(shader, 1, &sourceCStr, nullptr);
		glCompileShader(shader);

		int success = 0;
		glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
		if (!success)
		{
			int infoLogLength = 0;
			glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &infoLogLength);

			std::vector<char> infoLog(infoLogLength);
			glGetShaderInfoLog(shader, infoLogLength, &infoLogLength, infoLog.data());

			AQC_CORE_ERROR("Shader compilation failed: {0}", infoLog.data());
			glDeleteShader(shader);
			return 0;
		}

		return shader;
	}

	OpenGLShader::OpenGLShader(const std::string& vertexSrc, const std::string& fragmentSrc)
	{
		uint32_t vertexShader = CompileShader(GL_VERTEX_SHADER, vertexSrc);
		uint32_t fragmentShader = CompileShader(GL_FRAGMENT_SHADER, fragmentSrc);

		m_RendererID = glCreateProgram();
		glAttachShader(m_RendererID, vertexShader);
		glAttachShader(m_RendererID, fragmentShader);
		glLinkProgram(m_RendererID);

		int success = 0;
		glGetProgramiv(m_RendererID, GL_LINK_STATUS, &success);
		if (!success)
		{
			int infoLogLength = 0;
			glGetProgramiv(m_RendererID, GL_INFO_LOG_LENGTH, &infoLogLength);

			std::vector<char> infoLog(infoLogLength);
			glGetProgramInfoLog(m_RendererID, infoLogLength, &infoLogLength, infoLog.data());

			AQC_CORE_ERROR("Shader link failed: {0}", infoLog.data());
			glDeleteProgram(m_RendererID);
			m_RendererID = 0;
		}

		glDetachShader(m_RendererID, vertexShader);
		glDetachShader(m_RendererID, fragmentShader);
		glDeleteShader(vertexShader);
		glDeleteShader(fragmentShader);
	}

	OpenGLShader::~OpenGLShader()
	{
		glDeleteProgram(m_RendererID);
	}

	void OpenGLShader::Bind() const
	{
		glUseProgram(m_RendererID);
	}

	void OpenGLShader::Unbind() const
	{
		glUseProgram(0);
	}

	int OpenGLShader::GetUniformLocation(const std::string& name)
	{
		auto it = m_UniformLocations.find(name);
		if (it != m_UniformLocations.end())
			return it->second;

		int location = glGetUniformLocation(m_RendererID, name.c_str());
		m_UniformLocations[name] = location;
		return location;
	}

	void OpenGLShader::SetInt(const std::string& name, int value)
	{
		glUniform1i(GetUniformLocation(name), value);
	}

	void OpenGLShader::SetFloat(const std::string& name, float value)
	{
		glUniform1f(GetUniformLocation(name), value);
	}

	void OpenGLShader::SetFloat2(const std::string& name, float x, float y)
	{
		glUniform2f(GetUniformLocation(name), x, y);
	}

	void OpenGLShader::SetFloat4(const std::string& name, float x, float y, float z, float w)
	{
		glUniform4f(GetUniformLocation(name), x, y, z, w);
	}

	void OpenGLShader::SetMat4(const std::string& name, const float* value)
	{
		glUniformMatrix4fv(GetUniformLocation(name), 1, GL_FALSE, value);
	}
}
