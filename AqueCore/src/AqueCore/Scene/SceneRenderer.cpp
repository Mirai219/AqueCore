#include "AqueCore/Scene/SceneRenderer.h"

#include "AqueCore/Log.h"
#include "AqueCore/Renderer/OrthographicCamera.h"
#include "AqueCore/Renderer/PerspectiveCamera.h"
#include "AqueCore/Renderer/Renderer.h"
#include "AqueCore/Renderer/Renderer2D.h"
#include "AqueCore/Renderer/TextLayout.h"
#include "AqueCore/Scene/Components/CameraComponent.h"
#include "AqueCore/Scene/Components/SpriteRendererComponent.h"
#include "AqueCore/Scene/Components/TextComponent.h"
#include "AqueCore/Scene/Components/TransformComponent.h"

#include <glm/gtc/matrix_transform.hpp>

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <vector>

namespace AQC
{
	namespace
	{
		struct RenderItem
		{
			int SortingOrder = 0;
			uint32_t EntityID = 0;
			bool IsText = false;
			Entity Entity = NullEntity;
		};
	}

	void SceneRenderer::Render(const Scene& scene, float aspectRatio)
	{
		const Entity cameraEntity = scene.GetPrimaryCamera();
		if (cameraEntity == NullEntity)
		{
			AQC_CORE_WARN("SceneRenderer: no camera found");
			return;
		}

		const CameraComponent& cameraComponent = scene.GetComponent<CameraComponent>(cameraEntity);
		const glm::mat4 cameraWorld = scene.GetWorldTransform(cameraEntity);
		const glm::vec3 cameraTranslation(cameraWorld[3]);
		const glm::vec3 cameraZAxis(cameraWorld[2]);
		const glm::vec3 cameraForward = glm::dot(cameraZAxis, cameraZAxis) > 0.0f
			? -glm::normalize(cameraZAxis)
			: glm::vec3(0.0f, 0.0f, -1.0f);
		const float cameraRotation = glm::degrees(std::atan2(cameraWorld[1][0], cameraWorld[0][0]));

		const float aspect = aspectRatio > 0.0f ? aspectRatio : (16.0f / 9.0f);

		Renderer::SetClearColor(
			cameraComponent.ClearColor.r,
			cameraComponent.ClearColor.g,
			cameraComponent.ClearColor.b,
			cameraComponent.ClearColor.a
		);
		Renderer::Clear();

		if (cameraComponent.Projection == CameraProjection::Orthographic)
		{
			const float halfHeight = cameraComponent.OrthographicSize;
			OrthographicCamera camera(
				-halfHeight * aspect,
				halfHeight * aspect,
				-halfHeight,
				halfHeight,
				-1.0f,
				1.0f
			);
			camera.SetPosition(cameraTranslation);
			camera.SetRotation(cameraRotation);
			Renderer2D::BeginScene(camera);
		}
		else
		{
			PerspectiveCamera camera(
				cameraComponent.PerspectiveFOV,
				aspect,
				cameraComponent.NearClip,
				cameraComponent.FarClip
			);
			camera.SetPosition(cameraTranslation);
			camera.SetTarget(cameraTranslation + cameraForward);
			Renderer2D::BeginScene(camera);
		}

		std::vector<RenderItem> items;
		items.reserve(scene.GetEntities().size());

		auto sprites = scene.GetRegistry().view<TransformComponent, SpriteRendererComponent>();
		for (Entity entity : sprites)
		{
			const auto& sprite = sprites.get<SpriteRendererComponent>(entity);
			items.push_back(RenderItem{
				sprite.SortingOrder,
				static_cast<uint32_t>(entt::to_integral(entity)),
				false,
				entity
			});
		}

		auto texts = scene.GetRegistry().view<TransformComponent, TextComponent>();
		for (Entity entity : texts)
		{
			const auto& text = texts.get<TextComponent>(entity);
			items.push_back(RenderItem{
				text.SortingOrder,
				static_cast<uint32_t>(entt::to_integral(entity)),
				true,
				entity
			});
		}

		std::sort(items.begin(), items.end(), [](const RenderItem& lhs, const RenderItem& rhs)
		{
			if (lhs.SortingOrder != rhs.SortingOrder)
				return lhs.SortingOrder < rhs.SortingOrder;
			return lhs.EntityID < rhs.EntityID;
		});

		for (const RenderItem& item : items)
		{
			const glm::mat4 world = scene.GetWorldTransform(item.Entity);

			if (item.IsText)
			{
				const auto& text = scene.GetComponent<TextComponent>(item.Entity);
				if (!text.Font)
					continue;

				const glm::vec3 position(world[3]);
				const float worldScale = glm::length(glm::vec3(world[0]));
				const float scale = text.Scale * (worldScale > 0.0f ? worldScale : 1.0f);
				const TextLayout layout(
					text.Font,
					text.Text,
					text.MaxWidth * (worldScale > 0.0f ? worldScale : 1.0f),
					scale,
					text.LineSpacing
				);

				Renderer2D::DrawTextLayout(layout, glm::vec2(position.x, position.y), text.Color);
			}
			else
			{
				const auto& sprite = scene.GetComponent<SpriteRendererComponent>(item.Entity);
				const glm::mat4 transform = world * glm::scale(
					glm::mat4(1.0f),
					glm::vec3(sprite.Size.x, sprite.Size.y, 1.0f)
				);
				Renderer2D::DrawQuad(transform, sprite.Texture, sprite.Color, sprite.Tiling);
			}
		}

		Renderer2D::EndScene();
	}
}
