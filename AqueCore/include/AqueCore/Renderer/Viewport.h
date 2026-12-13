#pragma once

#include <cstdint>

namespace AQC
{
	struct ViewportRect
	{
		int X = 0;
		int Y = 0;
		int Width = 0;
		int Height = 0;
	};

	// Fits a fixed virtual resolution into a window with black bars on the
	// remaining space.
	inline ViewportRect CalculateAspectFitViewport(
		uint32_t windowWidth,
		uint32_t windowHeight,
		uint32_t virtualWidth,
		uint32_t virtualHeight
	)
	{
		if (windowWidth == 0 || windowHeight == 0 || virtualWidth == 0 || virtualHeight == 0)
			return { 0, 0, static_cast<int>(windowWidth), static_cast<int>(windowHeight) };

		const float windowAspect = static_cast<float>(windowWidth) / static_cast<float>(windowHeight);
		const float virtualAspect = static_cast<float>(virtualWidth) / static_cast<float>(virtualHeight);

		int width = static_cast<int>(windowWidth);
		int height = static_cast<int>(windowHeight);
		int x = 0;
		int y = 0;

		if (windowAspect > virtualAspect)
		{
			width = static_cast<int>(static_cast<float>(windowHeight) * virtualAspect);
			x = (static_cast<int>(windowWidth) - width) / 2;
		}
		else
		{
			height = static_cast<int>(static_cast<float>(windowWidth) / virtualAspect);
			y = (static_cast<int>(windowHeight) - height) / 2;
		}

		return { x, y, width, height };
	}
}
