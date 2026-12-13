#pragma once

#include <glm/glm.hpp>

namespace AQC
{
	enum class CameraProjection
	{
		Orthographic = 0,
		Perspective = 1
	};

	struct CameraComponent
	{
		CameraProjection Projection = CameraProjection::Orthographic;
		float OrthographicSize = 540.0f;
		float PerspectiveFOV = 45.0f;
		float NearClip = 0.1f;
		float FarClip = 5000.0f;
		bool Primary = true;
		glm::vec4 ClearColor{ 0.0f, 0.0f, 0.0f, 1.0f };
	};
}
