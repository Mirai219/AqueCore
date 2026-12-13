#pragma once

#include "AqueCore/Renderer/Camera.h"

#include <glm/glm.hpp>

#include <cstdint>

namespace AQC
{
	class PerspectiveCamera : public Camera
	{
	public:
		PerspectiveCamera(
			float fovDegrees,
			float aspectRatio,
			float nearClip = 0.1f,
			float farClip = 1000.0f
		);

		void SetViewportSize(uint32_t width, uint32_t height);
		void SetFOV(float fovDegrees);
		void SetClipPlanes(float nearClip, float farClip);

		const glm::vec3& GetPosition() const { return m_Position; }
		void SetPosition(const glm::vec3& position);

		const glm::vec3& GetTarget() const { return m_Target; }
		void SetTarget(const glm::vec3& target);

		float GetFOV() const { return m_FOV; }
		float GetAspectRatio() const { return m_AspectRatio; }

		const glm::mat4& GetProjectionMatrix() const override { return m_ProjectionMatrix; }
		const glm::mat4& GetViewMatrix() const override { return m_ViewMatrix; }
		const glm::mat4& GetViewProjectionMatrix() const override { return m_ViewProjectionMatrix; }

	private:
		void RecalculateProjection();
		void RecalculateViewMatrix();
		void UpdateViewProjection();

		float m_FOV = 45.0f;
		float m_AspectRatio = 16.0f / 9.0f;
		float m_NearClip = 0.1f;
		float m_FarClip = 1000.0f;

		glm::vec3 m_Position{ 0.0f, 0.0f, 3.0f };
		glm::vec3 m_Target{ 0.0f };

		glm::mat4 m_ProjectionMatrix{ 1.0f };
		glm::mat4 m_ViewMatrix{ 1.0f };
		glm::mat4 m_ViewProjectionMatrix{ 1.0f };
	};
}
