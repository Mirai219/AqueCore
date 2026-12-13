#include "AqueCore.h"

#include <imgui.h>

#include <cmath>

class SandboxLayer : public AQC::Layer
{
public:
	SandboxLayer()
		: Layer("SandboxLayer")
	{
		AQC::AssetManager::Init("assets");
		m_Background = AQC::AssetManager::LoadTexture("checker.png");
		m_Character = AQC::AssetManager::LoadTexture("character.png");
		m_Font = AQC::Font::Create("assets/fonts/NotoSansSC-Demo.otf", 48.0f);

		if (!m_Font)
			AQC_CORE_ERROR("Failed to load demo font");

		m_PerspectiveCamera.SetPosition(glm::vec3(960.0f, 540.0f, 1500.0f));
		m_PerspectiveCamera.SetTarget(glm::vec3(960.0f, 540.0f, 0.0f));

		AQC_INFO(
			"Sandbox initialized: background {0}x{1}, character {2}x{3}",
			m_Background->GetWidth(),
			m_Background->GetHeight(),
			m_Character->GetWidth(),
			m_Character->GetHeight()
		);
	}

	void OnUpdate(AQC::Timestep ts) override
	{
		m_Time += ts.GetSeconds();

		auto& window = AQC::Application::Get().GetWindow();
		m_Viewport = AQC::CalculateAspectFitViewport(
			window.GetWidth(),
			window.GetHeight(),
			kVirtualWidth,
			kVirtualHeight
		);
		AQC::Renderer::SetViewport(m_Viewport.X, m_Viewport.Y, m_Viewport.Width, m_Viewport.Height);

		if (m_UsePerspective)
		{
			m_PerspectiveCamera.SetViewportSize(
				static_cast<uint32_t>(m_Viewport.Width),
				static_cast<uint32_t>(m_Viewport.Height)
			);
			AQC::Renderer2D::BeginScene(m_PerspectiveCamera);
		}
		else
		{
			AQC::Renderer2D::BeginScene(m_OrthoCamera);
		}

		AQC::Renderer2D::DrawQuad(
			glm::vec2(960.0f, 540.0f),
			glm::vec2(1920.0f, 1080.0f),
			m_Background,
			glm::vec4(1.0f)
		);

		const float bob = std::sin(m_Time * 2.0f) * 18.0f;

		AQC::Sprite character;
		character.Texture = m_Character;
		character.Size = glm::vec2(420.0f, 420.0f);

		character.Position = glm::vec2(560.0f, 540.0f + bob);
		character.Color = glm::vec4(1.0f);
		AQC::Renderer2D::DrawSprite(character);

		character.Position = glm::vec2(1360.0f, 540.0f - bob);
		character.Color = glm::vec4(0.85f, 0.85f, 1.0f, 1.0f);
		AQC::Renderer2D::DrawSprite(character);

		AQC::Renderer2D::DrawQuad(
			glm::vec2(960.0f, 900.0f),
			glm::vec2(1800.0f, 230.0f),
			glm::vec4(0.0f, 0.0f, 0.0f, 0.55f)
		);

		if (m_Font)
		{
			AQC::Renderer2D::DrawString(
				m_Font,
				"Hello AqueCore",
				glm::vec2(120.0f, 1000.0f),
				glm::vec4(1.0f),
				m_TextScale
			);

			AQC::Renderer2D::DrawString(
				m_Font,
				"你好，世界！视觉小说引擎",
				glm::vec2(120.0f, 910.0f),
				glm::vec4(1.0f, 0.9f, 0.4f, 1.0f),
				m_TextScale
			);
		}

		AQC::Renderer2D::EndScene();
	}

	void OnImGuiRender() override
	{
		ImGui::Begin("Sandbox");
		ImGui::Text("Camera: %s", m_UsePerspective ? "Perspective (3D test)" : "Orthographic");
		ImGui::Checkbox("Use perspective camera", &m_UsePerspective);
		ImGui::Separator();
		ImGui::Text(
			"Viewport: x=%d y=%d %dx%d",
			m_Viewport.X,
			m_Viewport.Y,
			m_Viewport.Width,
			m_Viewport.Height
		);
		ImGui::Text("Virtual resolution: %ux%u", kVirtualWidth, kVirtualHeight);

		const AQC::Renderer2D::Statistics& stats = AQC::Renderer2D::GetStats();
		ImGui::Text("Draw calls: %u", stats.DrawCalls);
		ImGui::Text("Quads: %u", stats.QuadCount);

		ImGui::Separator();
		ImGui::Text("Background: %ux%u", m_Background->GetWidth(), m_Background->GetHeight());
		ImGui::Text("Character: %ux%u", m_Character->GetWidth(), m_Character->GetHeight());
		ImGui::Separator();

		if (m_Font)
		{
			const AQC::Ref<AQC::Texture2D>& atlas = m_Font->GetAtlas();
			ImGui::Text(
				"Font: %.0f px, atlas %ux%u, glyphs %u",
				m_Font->GetPixelHeight(),
				atlas->GetWidth(),
				atlas->GetHeight(),
				static_cast<unsigned>(m_Font->GetGlyphCount())
			);
			ImGui::Text("Ascent: %.1f  Descent: %.1f", m_Font->GetAscent(), m_Font->GetDescent());

			const glm::vec2 textSize = AQC::Renderer2D::MeasureText(
				m_Font,
				"你好，世界！视觉小说引擎",
				m_TextScale
			);
			ImGui::Text("Chinese line: %.1f x %.1f", textSize.x, textSize.y);
			ImGui::SliderFloat("Text scale", &m_TextScale, 0.5f, 2.0f);
		}

		ImGui::Text("Time: %.2f s  FPS: %.1f", m_Time, ImGui::GetIO().Framerate);
		ImGui::End();
	}

private:
	static constexpr uint32_t kVirtualWidth = 1920;
	static constexpr uint32_t kVirtualHeight = 1080;

	AQC::OrthographicCamera m_OrthoCamera{ 0.0f, 1920.0f, 0.0f, 1080.0f };
	AQC::PerspectiveCamera m_PerspectiveCamera{ 45.0f, 16.0f / 9.0f, 0.1f, 5000.0f };

	AQC::Ref<AQC::Texture2D> m_Background;
	AQC::Ref<AQC::Texture2D> m_Character;
	AQC::Ref<AQC::Font> m_Font;

	AQC::ViewportRect m_Viewport;
	bool m_UsePerspective = false;
	float m_TextScale = 1.0f;
	float m_Time = 0.0f;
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
