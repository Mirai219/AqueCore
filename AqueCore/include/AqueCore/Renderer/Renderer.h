#pragma once

#include <memory>
#include "AqueCore/Renderer/RendererAPI.h"
#include "AqueCore/Renderer/Shader.h"
#include "AqueCore/Renderer/VertexArray.h"

namespace AQC
{
	class Renderer
	{
	public:
		static void Init();

		static void BeginFrame();
		static void EndFrame();

		static void SetClearColor(float r, float g, float b, float a);
		static void Clear();
		static void SetViewport(int x, int y, int width, int height);
		static void Submit(const Ref<Shader>& shader, const Ref<VertexArray>& vertexArray);
		static void Submit(const Ref<Shader>& shader, const Ref<VertexArray>& vertexArray, uint32_t indexCount);

	private:
		static std::unique_ptr<RendererAPI> s_RendererAPI;
	};
}
