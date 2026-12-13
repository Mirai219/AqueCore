#pragma once

#include "AqueCore/Scene/Components/CameraComponent.h"
#include "AqueCore/Scene/Components/HierarchyComponent.h"
#include "AqueCore/Scene/Components/SpriteRendererComponent.h"
#include "AqueCore/Scene/Components/TagComponent.h"
#include "AqueCore/Scene/Components/TextComponent.h"
#include "AqueCore/Scene/Components/TransformComponent.h"
#include "AqueCore/Scene/Entity.h"

#include <entt/entt.hpp>
#include <glm/glm.hpp>

#include <string>
#include <utility>
#include <vector>

namespace AQC
{
	class Scene
	{
	public:
		Scene() = default;
		~Scene() = default;

		Entity CreateEntity(const std::string& name = "Entity");
		void DestroyEntity(Entity entity);
		void Clear();

		bool IsValid(Entity entity) const { return m_Registry.valid(entity); }

		entt::registry& GetRegistry() { return m_Registry; }
		const entt::registry& GetRegistry() const { return m_Registry; }
		const std::vector<Entity>& GetEntities() const { return m_Entities; }

		Entity GetEntityByName(const std::string& name) const;

		template<typename T, typename... Args>
		T& AddComponent(Entity entity, Args&&... args)
		{
			return m_Registry.emplace<T>(entity, std::forward<Args>(args)...);
		}

		template<typename T>
		T& GetComponent(Entity entity)
		{
			return m_Registry.get<T>(entity);
		}

		template<typename T>
		const T& GetComponent(Entity entity) const
		{
			return m_Registry.get<T>(entity);
		}

		template<typename T>
		bool HasComponent(Entity entity) const
		{
			return m_Registry.all_of<T>(entity);
		}

		template<typename T>
		void RemoveComponent(Entity entity)
		{
			m_Registry.remove<T>(entity);
		}

		template<typename... T>
		auto View()
		{
			return m_Registry.view<T...>();
		}

		void SetParent(Entity child, Entity parent);
		void RemoveParent(Entity child);
		Entity GetParent(Entity child) const;
		const std::vector<Entity>& GetChildren(Entity parent) const;

		glm::mat4 GetWorldTransform(Entity entity) const;
		Entity GetPrimaryCamera() const;

	private:
		void RemoveFromParent(Entity child);
		bool IsDescendantOf(Entity entity, Entity ancestor) const;

		entt::registry m_Registry;
		std::vector<Entity> m_Entities;
	};
}
