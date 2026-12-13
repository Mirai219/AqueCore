#pragma once

#include "AqueCore/Scene/Scene.h"

namespace AQC
{
	class SceneRenderer
	{
	public:
		static void Render(const Scene& scene, float aspectRatio);
	};
}
