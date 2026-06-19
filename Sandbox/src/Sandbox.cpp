#include "AqueCore.h"

class TriangleLayer : public AQC::Layer
{
public:
	TriangleLayer()
		: Layer("TriangleLayer")
	{
		m_VertexArray = AQC::VertexArray::Create();

		float vertices[] = {
			-0.5f, -0.5f, 0.0f,
			 0.5f, -0.5f, 0.0f,
			 0.0f,  0.5f, 0.0f
		};

		AQC::Ref<AQC::VertexBuffer> vertexBuffer = AQC::VertexBuffer::Create(vertices, sizeof(vertices));
		vertexBuffer->SetLayout({
			{ AQC::ShaderDataType::Float3, "a_Position" }
		});
		m_VertexArray->AddVertexBuffer(vertexBuffer);

		uint32_t indices[] = { 0, 1, 2 };
		AQC::Ref<AQC::IndexBuffer> indexBuffer = AQC::IndexBuffer::Create(indices, 3);
		m_VertexArray->SetIndexBuffer(indexBuffer);

		const std::string vertexSrc = R"(
			#version 330 core

			layout(location = 0) in vec3 a_Position;

			void main()
			{
				gl_Position = vec4(a_Position, 1.0);
			}
		)";

		const std::string fragmentSrc = R"(
			#version 330 core

			layout(location = 0) out vec4 color;

			void main()
			{
				color = vec4(0.15, 0.55, 0.95, 1.0);
			}
		)";

		m_Shader = AQC::Shader::Create(vertexSrc, fragmentSrc);
	}

	void OnUpdate() override
	{
		AQC::Renderer::Submit(m_Shader, m_VertexArray);
	}

private:
	AQC::Ref<AQC::Shader> m_Shader;
	AQC::Ref<AQC::VertexArray> m_VertexArray;
};

class Sandbox : public AQC::Application
{
public:
	Sandbox()
	{
		PushLayer(new TriangleLayer());
		AQC_INFO("Create Sandbox Successfully!");
	}
};

AQC::Application* AQC::CreateApplication()
{
	return new Sandbox();
}
