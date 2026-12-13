#include "AqueCore/Renderer/PerspectiveCamera.h"

#include <glm/gtc/matrix_transform.hpp>

namespace AQC
{
	PerspectiveCamera::PerspectiveCamera(
		float fovDegrees,
		float aspectRatio,
		float nearClip,
		float farClip
	)
		: m_FOV(fovDegrees),
		  m_AspectRatio(aspectRatio),
		  m_NearClip(nearClip),
		  m_FarClip(farClip)
	{
		RecalculateViewMatrix();
		RecalculateProjection();
	}

	void PerspectiveCamera::SetViewportSize(uint32_t width, uint32_t height)
	{
		if (width == 0 || height == 0)
			return;

		m_AspectRatio = static_cast<float>(width) / static_cast<float>(height);
		RecalculateProjection();
	}

	void PerspectiveCamera::SetFOV(float fovDegrees)
	{
		m_FOV = fovDegrees;
		RecalculateProjection();
	}

	void PerspectiveCamera::SetClipPlanes(float nearClip, float farClip)
	{
		m_NearClip = nearClip;
		m_FarClip = farClip;
		RecalculateProjection();
	}

	void PerspectiveCamera::SetPosition(const glm::vec3& position)
	{
		m_Position = position;
		RecalculateViewMatrix();
		UpdateViewProjection();
	}

	void PerspectiveCamera::SetTarget(const glm::vec3& target)
	{
		m_Target = target;
		RecalculateViewMatrix();
		UpdateViewProjection();
	}

	void PerspectiveCamera::RecalculateProjection()
	{
		m_ProjectionMatrix = glm::perspective(
			glm::radians(m_FOV),
			m_AspectRatio,
			m_NearClip,
			m_FarClip
		);
		UpdateViewProjection();
	}

	void PerspectiveCamera::RecalculateViewMatrix()
	{
		glm::vec3 target = m_Target;
		if (glm::length(m_Position - target) < 0.0001f)
			target = m_Position + glm::vec3(0.0f, 0.0f, -1.0f);

		m_ViewMatrix = glm::lookAt(m_Position, target, glm::vec3(0.0f, 1.0f, 0.0f));
	}

	void PerspectiveCamera::UpdateViewProjection()
	{
		m_ViewProjectionMatrix = m_ProjectionMatrix * m_ViewMatrix;
	}
}
