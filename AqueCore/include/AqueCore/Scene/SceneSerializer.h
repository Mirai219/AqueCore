#pragma once

#include "AqueCore/Scene/Scene.h"

#include <string>

namespace AQC
{
	class SceneSerializer
	{
	public:
		static bool Serialize(const Scene& scene, const std::string& path);
		static bool Deserialize(Scene& scene, const std::string& path);
	};
}
