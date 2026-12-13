#include "AqueCore.h"
#include "AqueCore/Events/KeyEvent.h"
#include "AqueCore/Events/MouseEvent.h"

#include <imgui.h>

#include <cmath>
#include <cstddef>
#include <string>
#include <vector>

class SandboxLayer : public AQC::Layer
{
public:
	SandboxLayer()
		: Layer("SandboxLayer")
	{
		AQC::AssetManager::Init("assets");
		m_Background = AQC::AssetManager::LoadTexture("checker.png");
		m_Character = AQC::AssetManager::LoadTexture("character.png");
		m_Font = AQC::AssetManager::LoadFont("fonts/NotoSansSC-Demo.otf", 48.0f);

		if (!m_Font)
			AQC_CORE_ERROR("Failed to load demo font");

		m_Lines = {
			{
				"AQC",
				"你好，世界！欢迎来到 AqueCore 的视觉小说示例。这里展示中文自动换行、标点避头尾。"
			},
			{
				"旁白",
				"点击鼠标或按空格继续。"
			}
		};

		CreateScene();
		SetDialogueLine(0);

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

		UpdateCameraComponent();
		UpdateCharacterAnimation();

		const float aspect = m_Viewport.Height > 0
			? static_cast<float>(m_Viewport.Width) / static_cast<float>(m_Viewport.Height)
			: (16.0f / 9.0f);

		AQC::SceneRenderer::Render(m_Scene, aspect);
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
		ImGui::Text("Scene entities: %u", static_cast<unsigned>(m_Scene.GetEntities().size()));
		ImGui::Text("Transforms: %u", static_cast<unsigned>(m_Scene.GetRegistry().view<AQC::TransformComponent>().size()));
		ImGui::Text("Sprite renderers: %u", static_cast<unsigned>(m_Scene.GetRegistry().view<AQC::SpriteRendererComponent>().size()));
		ImGui::Text("Text components: %u", static_cast<unsigned>(m_Scene.GetRegistry().view<AQC::TextComponent>().size()));
		ImGui::Text("Cameras: %u", static_cast<unsigned>(m_Scene.GetRegistry().view<AQC::CameraComponent>().size()));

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

		ImGui::Separator();
		ImGui::Text(
			"Dialogue %u/%u",
			static_cast<unsigned>(m_LineIndex + 1),
			static_cast<unsigned>(m_Lines.size())
		);

		if (m_Scene.IsValid(m_BodyEntity) && m_Scene.HasComponent<AQC::TextComponent>(m_BodyEntity))
		{
			const auto& text = m_Scene.GetComponent<AQC::TextComponent>(m_BodyEntity);
			const AQC::TextLayout layout(
				text.Font,
				text.Text,
				text.MaxWidth,
				text.Scale,
				text.LineSpacing
			);
			ImGui::Text(
				"Layout: %.1f x %.1f, lines %u, glyphs %u",
				layout.GetSize().x,
				layout.GetSize().y,
				static_cast<unsigned>(layout.GetLines().size()),
				static_cast<unsigned>(layout.GetGlyphCount())
			);
		}

		if (ImGui::Button("Next line"))
			AdvanceDialogue();

		ImGui::Separator();
		if (ImGui::Button("Save Scene"))
		{
			m_SceneStatus = AQC::SceneSerializer::Serialize(m_Scene, "sandbox.scene.json")
				? "Saved sandbox.scene.json"
				: "Save failed";
		}
		ImGui::SameLine();
		if (ImGui::Button("Load Scene"))
		{
			if (AQC::SceneSerializer::Deserialize(m_Scene, "sandbox.scene.json"))
			{
				RefreshEntityHandles();
				m_SceneStatus = "Loaded sandbox.scene.json";
			}
			else
			{
				m_SceneStatus = "Load failed";
			}
		}
		ImGui::Text("Scene file: %s", m_SceneStatus.c_str());

		ImGui::Text("Time: %.2f s  FPS: %.1f", m_Time, ImGui::GetIO().Framerate);
		ImGui::End();
	}

private:
	struct DialogueLine
	{
		std::string Speaker;
		std::string Text;
	};

	bool OnMouseButtonPressed(AQC::MouseButtonPressedEvent& e)
	{
		if (e.GetMouseButton() != AQC::MouseButton::Left)
			return false;

		if (ImGui::GetIO().WantCaptureMouse)
			return false;

		AdvanceDialogue();
		return true;
	}

	bool OnKeyPressed(AQC::KeyPressedEvent& e)
	{
		if (e.GetKeyCode() != AQC::KeyCode::Space && e.GetKeyCode() != AQC::KeyCode::Enter)
			return false;

		if (ImGui::GetIO().WantCaptureKeyboard)
			return false;

		AdvanceDialogue();
		return true;
	}

	AQC::Entity CreateEntityAt(const std::string& name, const glm::vec3& position)
	{
		AQC::Entity entity = m_Scene.CreateEntity(name);
		auto& transform = m_Scene.AddComponent<AQC::TransformComponent>(entity);
		transform.Translation = position;
		return entity;
	}

	void CreateScene()
	{
		m_Scene.Clear();

		m_CameraEntity = CreateEntityAt("Main Camera", glm::vec3(960.0f, 540.0f, 0.0f));
		auto& camera = m_Scene.AddComponent<AQC::CameraComponent>(m_CameraEntity);
		camera.Projection = AQC::CameraProjection::Orthographic;
		camera.OrthographicSize = 540.0f;
		camera.Primary = true;
		camera.ClearColor = glm::vec4(0.02f, 0.025f, 0.035f, 1.0f);

		m_StageEntity = CreateEntityAt("Stage", glm::vec3(0.0f));

		AQC::Entity background = CreateEntityAt("Background", glm::vec3(960.0f, 540.0f, 0.0f));
		auto& backgroundSprite = m_Scene.AddComponent<AQC::SpriteRendererComponent>(background);
		backgroundSprite.Texture = m_Background;
		backgroundSprite.Size = glm::vec2(1920.0f, 1080.0f);
		backgroundSprite.SortingOrder = -100;
		m_Scene.SetParent(background, m_StageEntity);

		m_LeftCharacter = CreateEntityAt("Character Left", glm::vec3(560.0f, 540.0f, 0.0f));
		auto& leftSprite = m_Scene.AddComponent<AQC::SpriteRendererComponent>(m_LeftCharacter);
		leftSprite.Texture = m_Character;
		leftSprite.Size = glm::vec2(420.0f, 420.0f);
		leftSprite.SortingOrder = 0;
		m_Scene.SetParent(m_LeftCharacter, m_StageEntity);

		m_RightCharacter = CreateEntityAt("Character Right", glm::vec3(1360.0f, 540.0f, 0.0f));
		auto& rightSprite = m_Scene.AddComponent<AQC::SpriteRendererComponent>(m_RightCharacter);
		rightSprite.Texture = m_Character;
		rightSprite.Size = glm::vec2(420.0f, 420.0f);
		rightSprite.Color = glm::vec4(0.85f, 0.85f, 1.0f, 1.0f);
		rightSprite.SortingOrder = 0;
		m_Scene.SetParent(m_RightCharacter, m_StageEntity);

		m_DialogueRootEntity = CreateEntityAt("Dialogue UI", glm::vec3(0.0f));

		AQC::Entity panel = CreateEntityAt("Dialogue Panel", glm::vec3(960.0f, 250.0f, 0.0f));
		auto& panelSprite = m_Scene.AddComponent<AQC::SpriteRendererComponent>(panel);
		panelSprite.Size = glm::vec2(1680.0f, 320.0f);
		panelSprite.Color = glm::vec4(0.02f, 0.025f, 0.035f, 0.82f);
		panelSprite.SortingOrder = 5;
		m_Scene.SetParent(panel, m_DialogueRootEntity);

		AQC::Entity namePlate = CreateEntityAt("Name Plate", glm::vec3(330.0f, 440.0f, 0.0f));
		auto& namePlateSprite = m_Scene.AddComponent<AQC::SpriteRendererComponent>(namePlate);
		namePlateSprite.Size = glm::vec2(300.0f, 60.0f);
		namePlateSprite.Color = glm::vec4(0.12f, 0.14f, 0.18f, 0.95f);
		namePlateSprite.SortingOrder = 6;
		m_Scene.SetParent(namePlate, m_DialogueRootEntity);

		m_SpeakerEntity = CreateEntityAt("Speaker", glm::vec3(210.0f, 462.0f, 0.0f));
		auto& speakerText = m_Scene.AddComponent<AQC::TextComponent>(m_SpeakerEntity);
		speakerText.Font = m_Font;
		speakerText.Color = glm::vec4(1.0f, 0.85f, 0.4f, 1.0f);
		speakerText.SortingOrder = 10;
		m_Scene.SetParent(m_SpeakerEntity, m_DialogueRootEntity);

		m_BodyEntity = CreateEntityAt("Dialogue Body", glm::vec3(210.0f, 380.0f, 0.0f));
		auto& bodyText = m_Scene.AddComponent<AQC::TextComponent>(m_BodyEntity);
		bodyText.Font = m_Font;
		bodyText.MaxWidth = 1500.0f;
		bodyText.LineSpacing = 8.0f;
		bodyText.SortingOrder = 10;
		m_Scene.SetParent(m_BodyEntity, m_DialogueRootEntity);

		AQC::Entity indicator = CreateEntityAt("Continue Indicator", glm::vec3(1750.0f, 120.0f, 0.0f));
		auto& indicatorSprite = m_Scene.AddComponent<AQC::SpriteRendererComponent>(indicator);
		indicatorSprite.Size = glm::vec2(18.0f, 18.0f);
		indicatorSprite.Color = glm::vec4(1.0f, 0.85f, 0.4f, 0.9f);
		indicatorSprite.SortingOrder = 10;
		m_Scene.SetParent(indicator, m_DialogueRootEntity);
	}

	void RefreshEntityHandles()
	{
		m_CameraEntity = m_Scene.GetEntityByName("Main Camera");
		m_StageEntity = m_Scene.GetEntityByName("Stage");
		m_DialogueRootEntity = m_Scene.GetEntityByName("Dialogue UI");
		m_LeftCharacter = m_Scene.GetEntityByName("Character Left");
		m_RightCharacter = m_Scene.GetEntityByName("Character Right");
		m_SpeakerEntity = m_Scene.GetEntityByName("Speaker");
		m_BodyEntity = m_Scene.GetEntityByName("Dialogue Body");

		if (m_Scene.IsValid(m_CameraEntity) && m_Scene.HasComponent<AQC::CameraComponent>(m_CameraEntity))
		{
			const auto& camera = m_Scene.GetComponent<AQC::CameraComponent>(m_CameraEntity);
			m_UsePerspective = camera.Projection == AQC::CameraProjection::Perspective;
		}
	}

	void UpdateCameraComponent()
	{
		if (!m_Scene.IsValid(m_CameraEntity)
			|| !m_Scene.HasComponent<AQC::CameraComponent>(m_CameraEntity)
			|| !m_Scene.HasComponent<AQC::TransformComponent>(m_CameraEntity))
		{
			return;
		}

		auto& camera = m_Scene.GetComponent<AQC::CameraComponent>(m_CameraEntity);
		camera.Projection = m_UsePerspective
			? AQC::CameraProjection::Perspective
			: AQC::CameraProjection::Orthographic;

		auto& transform = m_Scene.GetComponent<AQC::TransformComponent>(m_CameraEntity);
		transform.Translation.z = m_UsePerspective ? 1500.0f : 0.0f;
	}

	void UpdateCharacterAnimation()
	{
		const float bob = std::sin(m_Time * 2.0f) * 18.0f;

		if (m_Scene.IsValid(m_LeftCharacter)
			&& m_Scene.HasComponent<AQC::TransformComponent>(m_LeftCharacter))
		{
			m_Scene.GetComponent<AQC::TransformComponent>(m_LeftCharacter).Translation.y = 540.0f + bob;
		}

		if (m_Scene.IsValid(m_RightCharacter)
			&& m_Scene.HasComponent<AQC::TransformComponent>(m_RightCharacter))
		{
			m_Scene.GetComponent<AQC::TransformComponent>(m_RightCharacter).Translation.y = 540.0f - bob;
		}
	}

	void SetDialogueLine(std::size_t index)
	{
		if (m_Lines.empty())
			return;

		m_LineIndex = index % m_Lines.size();

		if (m_Scene.IsValid(m_BodyEntity) && m_Scene.HasComponent<AQC::TextComponent>(m_BodyEntity))
		{
			auto& text = m_Scene.GetComponent<AQC::TextComponent>(m_BodyEntity);
			text.Text = m_Lines[m_LineIndex].Text;
		}

		if (m_Scene.IsValid(m_SpeakerEntity) && m_Scene.HasComponent<AQC::TextComponent>(m_SpeakerEntity))
		{
			auto& text = m_Scene.GetComponent<AQC::TextComponent>(m_SpeakerEntity);
			text.Text = m_Lines[m_LineIndex].Speaker;
		}
	}

	void AdvanceDialogue()
	{
		if (m_Lines.empty())
			return;

		SetDialogueLine((m_LineIndex + 1) % m_Lines.size());
	}

	static constexpr uint32_t kVirtualWidth = 1920;
	static constexpr uint32_t kVirtualHeight = 1080;

	AQC::Scene m_Scene;
	std::vector<DialogueLine> m_Lines;
	std::size_t m_LineIndex = 0;

	AQC::Entity m_CameraEntity = AQC::NullEntity;
	AQC::Entity m_StageEntity = AQC::NullEntity;
	AQC::Entity m_DialogueRootEntity = AQC::NullEntity;
	AQC::Entity m_LeftCharacter = AQC::NullEntity;
	AQC::Entity m_RightCharacter = AQC::NullEntity;
	AQC::Entity m_SpeakerEntity = AQC::NullEntity;
	AQC::Entity m_BodyEntity = AQC::NullEntity;

	AQC::Ref<AQC::Texture2D> m_Background;
	AQC::Ref<AQC::Texture2D> m_Character;
	AQC::Ref<AQC::Font> m_Font;

	AQC::ViewportRect m_Viewport;
	std::string m_SceneStatus = "Not saved";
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
