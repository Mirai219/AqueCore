#include "AqueCore.h"
#include "AqueCore/Events/KeyEvent.h"
#include "AqueCore/Events/MouseEvent.h"

#include <imgui.h>

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <memory>
#include <string>
#include <vector>

class DialogueBox
{
public:
	explicit DialogueBox(const AQC::Ref<AQC::Font>& font)
		: m_Font(font)
	{
		m_Lines = {
			{
				"AQC",
				"你好，世界！欢迎来到 AqueCore 的视觉小说示例。这里展示中文自动换行、标点避头尾，以及逐字显示的打字机效果。"
			},
			{
				"旁白",
				"点击鼠标或按空格继续。"
			}
		};

		SetLine(0);
	}

	void Update(AQC::Timestep ts)
	{
		m_BlinkTime += ts.GetSeconds();

		if (m_Complete || !m_Layout)
			return;

		m_Timer += ts.GetSeconds();
		const std::size_t totalGlyphs = m_Layout->GetGlyphCount();
		std::size_t visibleGlyphs = static_cast<std::size_t>(m_Timer * m_CharactersPerSecond);

		if (visibleGlyphs >= totalGlyphs)
		{
			visibleGlyphs = totalGlyphs;
			m_Complete = true;
		}

		m_VisibleGlyphs = visibleGlyphs;
	}

	void Advance()
	{
		if (!m_Complete)
		{
			m_VisibleGlyphs = m_Layout ? m_Layout->GetGlyphCount() : 0;
			m_Complete = true;
			return;
		}

		SetLine((m_LineIndex + 1) % m_Lines.size());
	}

	void Draw() const
	{
		if (!m_Font || !m_Layout)
			return;

		// Dialogue panel.
		AQC::Renderer2D::DrawQuad(
			glm::vec2(960.0f, 250.0f),
			glm::vec2(1680.0f, 320.0f),
			glm::vec4(0.02f, 0.025f, 0.035f, 0.82f)
		);

		// Speaker name plate.
		AQC::Renderer2D::DrawQuad(
			glm::vec2(330.0f, 440.0f),
			glm::vec2(300.0f, 60.0f),
			glm::vec4(0.12f, 0.14f, 0.18f, 0.95f)
		);

		AQC::Renderer2D::DrawString(
			m_Font,
			m_Lines[m_LineIndex].Speaker,
			glm::vec2(210.0f, 462.0f),
			glm::vec4(1.0f, 0.85f, 0.4f, 1.0f)
		);

		AQC::Renderer2D::DrawTextLayout(
			*m_Layout,
			glm::vec2(210.0f, 380.0f),
			glm::vec4(1.0f),
			m_VisibleGlyphs
		);

		if (m_Complete)
		{
			const float blink = 0.35f + 0.65f * (0.5f + 0.5f * std::sin(m_BlinkTime * 5.0f));
			AQC::Renderer2D::DrawQuad(
				glm::vec2(1750.0f, 120.0f),
				glm::vec2(18.0f, 18.0f),
				glm::vec4(1.0f, 0.85f, 0.4f, blink)
			);
		}
	}

	const AQC::TextLayout* GetLayout() const { return m_Layout.get(); }
	std::size_t GetLineIndex() const { return m_LineIndex; }
	std::size_t GetLineCount() const { return m_Lines.size(); }
	std::size_t GetVisibleGlyphs() const { return m_VisibleGlyphs; }
	bool IsComplete() const { return m_Complete; }

	float GetCharactersPerSecond() const { return m_CharactersPerSecond; }

	void SetCharactersPerSecond(float charactersPerSecond)
	{
		m_CharactersPerSecond = std::max(1.0f, charactersPerSecond);
	}

private:
	struct Line
	{
		std::string Speaker;
		std::string Text;
	};

	void SetLine(std::size_t index)
	{
		m_LineIndex = index % m_Lines.size();
		m_Layout = std::make_unique<AQC::TextLayout>(
			m_Font,
			m_Lines[m_LineIndex].Text,
			1500.0f,
			1.0f,
			8.0f
		);
		m_VisibleGlyphs = 0;
		m_Timer = 0.0f;
		m_Complete = false;
	}

	AQC::Ref<AQC::Font> m_Font;
	std::vector<Line> m_Lines;
	std::unique_ptr<AQC::TextLayout> m_Layout;

	std::size_t m_LineIndex = 0;
	std::size_t m_VisibleGlyphs = 0;
	float m_Timer = 0.0f;
	float m_CharactersPerSecond = 18.0f;
	float m_BlinkTime = 0.0f;
	bool m_Complete = false;
};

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

		if (m_Font)
			m_Dialogue = std::make_unique<DialogueBox>(m_Font);
		else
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

		if (m_Dialogue)
			m_Dialogue->Update(ts);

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

		if (m_Dialogue)
			m_Dialogue->Draw();

		AQC::Renderer2D::EndScene();
	}

	void OnEvent(AQC::Event& e) override
	{
		AQC::EventDispatcher dispatcher(e);
		dispatcher.Dispatch<AQC::MouseButtonPressedEvent>(
			BIND_EVENT_FN(SandboxLayer::OnMouseButtonPressed)
		);
		dispatcher.Dispatch<AQC::KeyPressedEvent>(
			BIND_EVENT_FN(SandboxLayer::OnKeyPressed)
		);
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
		}

		if (m_Dialogue)
		{
			ImGui::Separator();
			ImGui::Text(
				"Dialogue %u/%u, visible %u glyphs",
				static_cast<unsigned>(m_Dialogue->GetLineIndex() + 1),
				static_cast<unsigned>(m_Dialogue->GetLineCount()),
				static_cast<unsigned>(m_Dialogue->GetVisibleGlyphs())
			);

			if (const AQC::TextLayout* layout = m_Dialogue->GetLayout())
			{
				ImGui::Text(
					"Layout: %.1f x %.1f, lines %u, glyphs %u",
					layout->GetSize().x,
					layout->GetSize().y,
					static_cast<unsigned>(layout->GetLines().size()),
					static_cast<unsigned>(layout->GetGlyphCount())
				);
			}

			float charactersPerSecond = m_Dialogue->GetCharactersPerSecond();
			if (ImGui::SliderFloat("Typewriter speed", &charactersPerSecond, 5.0f, 80.0f, "%.0f cps"))
				m_Dialogue->SetCharactersPerSecond(charactersPerSecond);

			if (ImGui::Button("Reveal / Next line"))
				m_Dialogue->Advance();
		}

		ImGui::Text("Time: %.2f s  FPS: %.1f", m_Time, ImGui::GetIO().Framerate);
		ImGui::End();
	}

private:
	bool OnMouseButtonPressed(AQC::MouseButtonPressedEvent& e)
	{
		if (e.GetMouseButton() != AQC::MouseButton::Left)
			return false;

		if (ImGui::GetIO().WantCaptureMouse)
			return false;

		if (m_Dialogue)
			m_Dialogue->Advance();

		return true;
	}

	bool OnKeyPressed(AQC::KeyPressedEvent& e)
	{
		if (e.GetKeyCode() != AQC::KeyCode::Space && e.GetKeyCode() != AQC::KeyCode::Enter)
			return false;

		if (ImGui::GetIO().WantCaptureKeyboard)
			return false;

		if (m_Dialogue)
			m_Dialogue->Advance();

		return true;
	}

	static constexpr uint32_t kVirtualWidth = 1920;
	static constexpr uint32_t kVirtualHeight = 1080;

	AQC::OrthographicCamera m_OrthoCamera{ 0.0f, 1920.0f, 0.0f, 1080.0f };
	AQC::PerspectiveCamera m_PerspectiveCamera{ 45.0f, 16.0f / 9.0f, 0.1f, 5000.0f };

	AQC::Ref<AQC::Texture2D> m_Background;
	AQC::Ref<AQC::Texture2D> m_Character;
	AQC::Ref<AQC::Font> m_Font;
	std::unique_ptr<DialogueBox> m_Dialogue;

	AQC::ViewportRect m_Viewport;
	bool m_UsePerspective = false;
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
