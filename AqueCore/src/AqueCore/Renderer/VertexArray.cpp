#include "AqueCore/Renderer/VertexArray.h"
#include "AqueCore/Renderer/RendererAPI.h"
#include "AqueCore/Renderer/OpenGL/OpenGLVertexArray.h"

namespace AQC
{
	Ref<VertexArray> VertexArray::Create()
	{
		switch (RendererAPI::GetAPI())
		{
		case RendererAPI::API::OpenGL:
			return CreateRef<OpenGLVertexArray>();
		case RendererAPI::API::None:
			return nullptr;
		}

		return nullptr;
	}
}
