#include "AqueCore/Application.h"
#include "AqueCore/Asset/AssetManager.h"
#include "AqueCore/Events/Event.h"
#include "AqueCore/Events/ApplicationEvent.h"
#include "AqueCore/Log.h"
#include "AqueCore/Renderer/Renderer.h"
#include "AqueCore/Renderer/Renderer2D.h"

#include <algorithm>
#include <chrono>

namespace AQC
{
	Application* Application::s_Instance = nullptr;

	Application::Application()
	{
		AQC_CORE_ASSERT(!s_Instance, "Application already exists!");
		s_Instance = this;
		m_Window = Window::Create();
		m_Window->SetEventCallback(BIND_EVENT_FN(Application::OnEvent));
		m_ImGuiLayer = new ImGuiLayer();
		PushOverlay(m_ImGuiLayer);

		Renderer::Init();
		Renderer2D::Init();
	}

	Application::~Application()
	{
		Renderer2D::Shutdown();
		AssetManager::Clear();
		s_Instance = nullptr;
	}

	void Application::Run()
	{
		auto lastFrameTime = std::chrono::high_resolution_clock::now();

		while (m_Running)
		{
			auto currentFrameTime = std::chrono::high_resolution_clock::now();
			float deltaTime = std::chrono::duration<float>(currentFrameTime - lastFrameTime).count();
			lastFrameTime = currentFrameTime;

			// Avoid huge simulation jumps after a breakpoint or window drag.
			deltaTime = std::min(deltaTime, 0.1f);
			Timestep timestep(deltaTime);

			Renderer::SetClearColor(0.0f, 0.0f, 0.0f, 1.0f);
			Renderer::Clear();

			for (auto& layer : m_LayerStack)
				layer->OnUpdate(timestep);

			// Game layers may set a letterboxed viewport. Restore the full
			// window before ImGui so editor/debug UI is not clipped.
			Renderer::SetViewport(
				0,
				0,
				static_cast<int>(m_Window->GetWidth()),
				static_cast<int>(m_Window->GetHeight())
			);

			m_ImGuiLayer->Begin();
			for (auto& layer : m_LayerStack)
				layer->OnImGuiRender();
			m_ImGuiLayer->End();

			m_Window->OnUpdate();
		}
	}

	void Application::OnEvent(Event& e)
	{
		EventDispatcher dispatcher(e);
		dispatcher.Dispatch<WindowCloseEvent>(BIND_EVENT_FN(Application::OnWindowClose));
		if (e.GetEventType() != EventType::MouseMoved)
			AQC_CORE_TRACE(e);

		for (auto it = m_LayerStack.end(); it != m_LayerStack.begin();)
		{
			(*--it)->OnEvent(e);
			if (e.HasHandled())
			{
				break;
			}
		}
	}

	bool Application::OnWindowClose(WindowCloseEvent& e)
	{
		m_Running = false;
		return true;
	}

	Window& Application::GetWindow() const
	{
		return *m_Window;
	}

	void Application::PushLayer(Layer* layer)
	{
		m_LayerStack.PushLayer(layer);
	}

	void Application::PushOverlay(Layer* layer)
	{
		m_LayerStack.PushOverlay(layer);
	}
}
