#pragma once

#include "AqueCore/Scene/Entity.h"

#include <vector>

namespace AQC
{
	struct HierarchyComponent
	{
		Entity Parent = NullEntity;
		std::vector<Entity> Children;
	};
}
