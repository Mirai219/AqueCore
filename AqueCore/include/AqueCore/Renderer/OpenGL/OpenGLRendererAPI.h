#pragma once

#include "AqueCore/Renderer/RendererAPI.h"

namespace AQC
{
	class OpenGLRendererAPI : public RendererAPI
	{
	public:
		void Init() override;
		void SetViewport(int x, int y, int width, int height) override;
		void SetClearColor(float r, float g, float b, float a) override;
		void Clear() override;
		void DrawIndexed(const Ref<VertexArray>& vertexArray) override;
		void DrawIndexed(const Ref<VertexArray>& vertexArray, uint32_t indexCount) override;
	};
}
