#pragma once

#include "AqueCore/Core.h"
#include "AqueCore/KeyCodes.h"
#include "AqueCore/MouseButtonCodes.h"

#include "AqueCore/Events/Event.h"

namespace AQC
{
	class AQC_API Input
	{
	public:
		inline static bool IsKeyDown(KeyCode key) { return s_Instance->IsKeyDownImpl(key); }
		inline static bool IsMouseButtonDown(MouseButton button) { return s_Instance->IsMouseButtonDownImpl(button); }
		inline static std::pair<float, float> GetMousePosition() { return { s_Instance->GetMousePositionImpl()}; }
		inline static float GetMouseX() { return s_Instance->GetMouseXImpl(); }
		inline static float GetMouseY() { return s_Instance->GetMouseYImpl(); }

	protected:
		virtual bool IsKeyDownImpl(KeyCode key) = 0;
		virtual bool IsMouseButtonDownImpl(MouseButton button) = 0;
		virtual std::pair<float, float> GetMousePositionImpl() = 0;
		virtual float GetMouseXImpl() = 0;
		virtual float GetMouseYImpl() = 0;

	private:
		static Input* s_Instance;
	};

}
