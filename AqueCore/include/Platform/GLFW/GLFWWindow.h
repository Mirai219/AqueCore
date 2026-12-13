#pragma once

#include "AqueCore/Core.h"
#include "AqueCore/Window.h"
#include "AqueCore/Renderer/GraphicsContext.h"

#include <memory>

struct GLFWwindow;

namespace AQC
{
	class AQC_API GLFWWindow : public Window
	{
	public:
		GLFWWindow(const WindowProps& props);
		virtual ~GLFWWindow();

		virtual void OnUpdate() override;

		void PollEvents() override;
		void SwapBuffers() override;

		bool IsVSync() const override;
		void SetVSync(bool enabled) override;

		inline unsigned int GetWidth() const override { return m_Data.Width; }
		inline unsigned int GetHeight() const override { return m_Data.Height; }

		void SetEventCallback(const EventCallbackFn callback) override;

		void* GetNativeWindow() const override;

	private:
		GLFWwindow* m_Window = nullptr;
		std::unique_ptr<GraphicsContext> m_Context;
		void Init(const WindowProps& props) override;
		void ShutDown() override;

		struct WindowData {
			std::string	Title;
			unsigned int Width = 0;
			unsigned int Height = 0;
			bool VSync = false;

			EventCallbackFn EventCallback;
		};

		WindowData m_Data;
	};
}
