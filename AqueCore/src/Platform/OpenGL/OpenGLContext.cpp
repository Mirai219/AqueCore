#include "Platform/OpenGL/OpenGLContext.h"
#include "AqueCore/Log.h"

#include <GLFW/glfw3.h>
#include <glad/glad.h>

namespace AQC
{
	OpenGLContext::OpenGLContext(GLFWwindow* windowHandle)
		: m_WindowHandle(windowHandle)
	{
		AQC_CORE_ASSERT(windowHandle, "Window handle is null!"); 
	}

	void OpenGLContext::Init()
	{
		glfwMakeContextCurrent(m_WindowHandle);
		int status = gladLoadGLLoader((GLADloadproc)glfwGetProcAddress);
		AQC_CORE_ASSERT(status, "Failed to initialize Glad!");
	}

	void OpenGLContext::SwapBuffers()
	{
		glfwSwapBuffers(m_WindowHandle);
	}
}
