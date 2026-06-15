#pragma once

#include "AqueCore/Input.h"

namespace AQC
{
	class AQC_API GLFWInput : public Input
	{
	protected:
		virtual bool IsKeyDownImpl(KeyCode keycode) override;
		virtual bool IsMouseButtonDownImpl(MouseButton button) override;
		virtual std::pair<float, float> GetMousePositionImpl() override;
		virtual float GetMouseXImpl() override;
		virtual float GetMouseYImpl() override;
	};
}