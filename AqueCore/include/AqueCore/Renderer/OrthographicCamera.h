#pragma once

#include "AqueCore/Renderer/Camera.h"

#include <glm/glm.hpp>

namespace AQC
{
	class OrthographicCamera : public Camera
	{
	public:
		OrthographicCamera(
			float left,
			float right,
			float bottom,
			float top,
			float nearClip = -1.0f,
			float farClip = 1.0f
		);

		void SetProjection(
			float left,
			float right,
			float bottom,
			float top,
			float nearClip = -1.0f,
			float farClip = 1.0f
		);

		const glm::vec3& GetPosition() const { return m_Position; }
		void SetPosition(const glm::vec3& position) { m_Position = position; RecalculateViewMatrix(); }

		float GetRotation() const { return m_Rotation; }
		void SetRotation(float rotation) { m_Rotation = rotation; RecalculateViewMatrix(); }

		const glm::mat4& GetProjectionMatrix() const override { return m_ProjectionMatrix; }
		const glm::mat4& GetViewMatrix() const override { return m_ViewMatrix; }
		const glm::mat4& GetViewProjectionMatrix() const override { return m_ViewProjectionMatrix; }

	private:
		void RecalculateViewMatrix();

		glm::mat4 m_ProjectionMatrix{ 1.0f };
		glm::mat4 m_ViewMatrix{ 1.0f };
		glm::mat4 m_ViewProjectionMatrix{ 1.0f };

		glm::vec3 m_Position{ 0.0f };
		float m_Rotation = 0.0f;
	};
}
