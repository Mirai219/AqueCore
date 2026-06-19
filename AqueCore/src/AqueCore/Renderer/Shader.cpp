#include "AqueCore/Renderer/Shader.h"
#include "AqueCore/Renderer/RendererAPI.h"
#include "AqueCore/Renderer/OpenGL/OpenGLShader.h"

namespace AQC
{
	Ref<Shader> Shader::Create(const std::string& vertexSrc, const std::string& fragmentSrc)
	{
		switch (RendererAPI::GetAPI())
		{
		case RendererAPI::API::OpenGL:
			return CreateRef<OpenGLShader>(vertexSrc, fragmentSrc);
		case RendererAPI::API::None:
			return nullptr;
		}

		return nullptr;
	}
}
