#include "AqueCore.h"

#include <imgui.h>

#include <cmath>

class SandboxLayer : public AQC::Layer
{
public:
	SandboxLayer()
		: Layer("SandboxLayer")
	{
		m_Texture = AQC::Texture2D::Create("assets/checker.png");

		// Full-screen quad in normalized device coordinates.
		float vertices[] = {
			// position          // texcoord
			-1.0f, -1.0f, 0.0f,  0.0f, 0.0f,
			 1.0f, -1.0f, 0.0f,  1.0f, 0.0f,
			 1.0f,  1.0f, 0.0f,  1.0f, 1.0f,
			-1.0f,  1.0f, 0.0f,  0.0f, 1.0f
		};

		uint32_t indices[] = { 0, 1, 2, 2, 3, 0 };

		m_VertexArray = AQC::VertexArray::Create();

		AQC::Ref<AQC::VertexBuffer> vertexBuffer =
			AQC::VertexBuffer::Create(vertices, sizeof(vertices));
		vertexBuffer->SetLayout({
			{ AQC::ShaderDataType::Float3, "a_Position" },
			{ AQC::ShaderDataType::Float2, "a_TexCoord" }
		});
		m_VertexArray->AddVertexBuffer(vertexBuffer);

		AQC::Ref<AQC::IndexBuffer> indexBuffer =
			AQC::IndexBuffer::Create(indices, 6);
		m_VertexArray->SetIndexBuffer(indexBuffer);

		const std::string vertexSrc = R"(
			#version 330 core

			layout(location = 0) in vec3 a_Position;
			layout(location = 1) in vec2 a_TexCoord;

			out vec2 v_TexCoord;

			void main()
			{
				v_TexCoord = a_TexCoord;
				gl_Position = vec4(a_Position, 1.0);
			}
		)";

		const std::string fragmentSrc = R"(
			#version 330 core

			in vec2 v_TexCoord;
			out vec4 color;

			uniform sampler2D u_Texture;
			uniform vec4 u_Tint;

			void main()
			{
				color = texture(u_Texture, v_TexCoord) * u_Tint;
			}
		)";

		m_Shader = AQC::Shader::Create(vertexSrc, fragmentSrc);

		AQC_INFO("Texture loaded: {0}x{1}", m_Texture->GetWidth(), m_Texture->GetHeight());
	}

	void OnUpdate(AQC::Timestep ts) override
	{
		m_Time += ts.GetSeconds();

		float pulse = 1.0f;
		if (m_PulseEnabled)
			pulse = 0.85f + 0.15f * std::sin(m_Time * 2.0f);

		m_Tint[0] = m_BaseTint[0] * pulse;
		m_Tint[1] = m_BaseTint[1] * pulse;
		m_Tint[2] = m_BaseTint[2] * pulse;
		m_Tint[3] = m_BaseTint[3];

		m_Texture->Bind(0);

		m_Shader->Bind();
		m_Shader->SetInt("u_Texture", 0);
		m_Shader->SetFloat4("u_Tint", m_Tint[0], m_Tint[1], m_Tint[2], m_Tint[3]);

		AQC::Renderer::Submit(m_Shader, m_VertexArray);
	}

	void OnImGuiRender() override
	{
		ImGui::SetNextWindowPos(ImVec2(12.0f, 12.0f), ImGuiCond_FirstUseEver);
		ImGui::Begin("Sandbox");
		ImGui::Text("Texture: %ux%u", m_Texture->GetWidth(), m_Texture->GetHeight());
		ImGui::Text("Time: %.2f s", m_Time);
		ImGui::Text("FPS: %.1f", ImGui::GetIO().Framerate);
		ImGui::Checkbox("Pulse tint", &m_PulseEnabled);
		ImGui::ColorEdit4("Base tint", m_BaseTint);
		ImGui::End();
	}

private:
	AQC::Ref<AQC::Shader> m_Shader;
	AQC::Ref<AQC::VertexArray> m_VertexArray;
	AQC::Ref<AQC::Texture2D> m_Texture;

	float m_Time = 0.0f;
	bool m_PulseEnabled = true;
	float m_BaseTint[4] = { 1.0f, 1.0f, 1.0f, 1.0f };
	float m_Tint[4] = { 1.0f, 1.0f, 1.0f, 1.0f };
};

class Sandbox : public AQC::Application
{
public:
	Sandbox()
	{
		PushLayer(new SandboxLayer());
		AQC_INFO("Create Sandbox Successfully!");
	}
};

AQC::Application* AQC::CreateApplication()
{
	return new Sandbox();
}
