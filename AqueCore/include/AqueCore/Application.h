#pragma once

#include "AqueCore/Core.h"
#include "AqueCore/Window.h"
#include "AqueCore/LayerStack.h"
#include "AqueCore/ImGuiLayer.h"

#include <memory>

namespace AQC
{
	class Event;
	class WindowCloseEvent;

	class AQC_API Application
	{
	public:
		Application();
		virtual ~Application();

		Application(const Application&) = delete;
		Application& operator=(const Application&) = delete;

		void Run();

		void OnEvent(Event& e);
		bool OnWindowClose(WindowCloseEvent& e);

		inline static Application& Get() { return *s_Instance; }

		Window& GetWindow() const;

		void PushLayer(Layer* layer);
		void PushOverlay(Layer* layer);

	private:
		bool m_Running = true;
		std::unique_ptr<Window> m_Window;
		static Application* s_Instance;
		LayerStack m_LayerStack;
		ImGuiLayer* m_ImGuiLayer;
	};

	// To be defined in CLIENT
	Application* CreateApplication();
}
