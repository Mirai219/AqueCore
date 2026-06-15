#include "Platform/GLFW/GLFWInput.h"
#include "AqueCore/Application.h"
#include "GLFW/glfw3.h"
#include "AqueCore/KeyCodes.h"

#include "Platform/GLFW/GLFWKeyMap.h"
#include "Platform/GLFW/GLFWMouseMap.h"

namespace AQC
{
	Input* Input::s_Instance = new GLFWInput();

	bool GLFWInput::IsKeyDownImpl(KeyCode keycode)
	{
		auto* window = static_cast<GLFWwindow*>(Application::Get().GetWindow().GetNativeWindow());
		auto state = glfwGetKey(window, AqueKeyToGLFWKey(keycode));
		return state == GLFW_PRESS || state == GLFW_REPEAT;
	}

	bool GLFWInput::IsMouseButtonDownImpl(MouseButton button)
	{
		auto* window = static_cast<GLFWwindow*>(Application::Get().GetWindow().GetNativeWindow());
		auto state = glfwGetMouseButton(window, AqueMouseButtonToGLFW(button));
		return state == GLFW_PRESS;
	}

	std::pair<float, float> GLFWInput::GetMousePositionImpl()
	{
		auto* window = static_cast<GLFWwindow*>(Application::Get().GetWindow().GetNativeWindow());
		double xPos, yPos;
		glfwGetCursorPos(window, &xPos, &yPos);
		return { (float)xPos, (float)yPos };
	}

	float GLFWInput::GetMouseXImpl()
	{
		auto [x, y] = GetMousePositionImpl();
		return (float)x;
	}

	float GLFWInput::GetMouseYImpl()
	{
		auto [x, y] = GetMousePositionImpl();
		return (float)y;
	}
}
