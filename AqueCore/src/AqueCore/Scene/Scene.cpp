#include "AqueCore/Scene/Scene.h"

#include "AqueCore/Log.h"

#include <glm/gtc/matrix_transform.hpp>

#include <algorithm>

namespace AQC
{
	Entity Scene::CreateEntity(const std::string& name)
	{
		Entity entity = m_Registry.create();
		m_Registry.emplace<TagComponent>(entity, TagComponent{ name });
		m_Registry.emplace<HierarchyComponent>(entity);
		m_Entities.push_back(entity);
		return entity;
	}

	void Scene::DestroyEntity(Entity entity)
	{
		if (!m_Registry.valid(entity))
			return;

		if (m_Registry.all_of<HierarchyComponent>(entity))
		{
			const std::vector<Entity> children = m_Registry.get<HierarchyComponent>(entity).Children;
			for (Entity child : children)
				DestroyEntity(child);
		}

		RemoveFromParent(entity);
		m_Registry.destroy(entity);
		m_Entities.erase(std::remove(m_Entities.begin(), m_Entities.end(), entity), m_Entities.end());
	}

	void Scene::Clear()
	{
		m_Registry.clear();
		m_Entities.clear();
	}

	Entity Scene::GetEntityByName(const std::string& name) const
	{
		auto view = m_Registry.view<TagComponent>();
		for (Entity entity : view)
		{
			if (view.get<TagComponent>(entity).Tag == name)
				return entity;
		}

		return NullEntity;
	}

	void Scene::SetParent(Entity child, Entity parent)
	{
		if (child == parent)
		{
			AQC_CORE_WARN("Cannot parent an entity to itself");
			return;
		}

		if (!m_Registry.valid(child) || !m_Registry.valid(parent))
		{
			AQC_CORE_WARN("Cannot set parent: entity is invalid");
			return;
		}

		if (IsDescendantOf(parent, child))
		{
			AQC_CORE_WARN("Cannot set parent: hierarchy cycle detected");
			return;
		}

		if (GetParent(child) == parent)
			return;

		RemoveFromParent(child);

		if (!m_Registry.all_of<HierarchyComponent>(child))
			m_Registry.emplace<HierarchyComponent>(child);
		if (!m_Registry.all_of<HierarchyComponent>(parent))
			m_Registry.emplace<HierarchyComponent>(parent);

		auto& childHierarchy = m_Registry.get<HierarchyComponent>(child);
		auto& parentHierarchy = m_Registry.get<HierarchyComponent>(parent);
		childHierarchy.Parent = parent;
		parentHierarchy.Children.push_back(child);
	}

	void Scene::RemoveParent(Entity child)
	{
		if (!m_Registry.valid(child))
			return;

		RemoveFromParent(child);
	}

	Entity Scene::GetParent(Entity child) const
	{
		if (!m_Registry.valid(child) || !m_Registry.all_of<HierarchyComponent>(child))
			return NullEntity;

		return m_Registry.get<HierarchyComponent>(child).Parent;
	}

	const std::vector<Entity>& Scene::GetChildren(Entity parent) const
	{
		static const std::vector<Entity> empty;
		if (!m_Registry.valid(parent) || !m_Registry.all_of<HierarchyComponent>(parent))
			return empty;

		return m_Registry.get<HierarchyComponent>(parent).Children;
	}

	glm::mat4 Scene::GetWorldTransform(Entity entity) const
	{
		glm::mat4 transform(1.0f);
		if (!m_Registry.valid(entity))
			return transform;

		if (m_Registry.all_of<TransformComponent>(entity))
		{
			const auto& local = m_Registry.get<TransformComponent>(entity);
			transform = glm::translate(transform, local.Translation);
			transform = glm::rotate(transform, glm::radians(local.Rotation.x), glm::vec3(1.0f, 0.0f, 0.0f));
			transform = glm::rotate(transform, glm::radians(local.Rotation.y), glm::vec3(0.0f, 1.0f, 0.0f));
			transform = glm::rotate(transform, glm::radians(local.Rotation.z), glm::vec3(0.0f, 0.0f, 1.0f));
			transform = glm::scale(transform, local.Scale);
		}

		if (m_Registry.all_of<HierarchyComponent>(entity))
		{
			const Entity parent = m_Registry.get<HierarchyComponent>(entity).Parent;
			if (parent != NullEntity && m_Registry.valid(parent))
				transform = GetWorldTransform(parent) * transform;
		}

		return transform;
	}

	Entity Scene::GetPrimaryCamera() const
	{
		auto view = m_Registry.view<CameraComponent>();
		for (Entity entity : view)
		{
			if (view.get<CameraComponent>(entity).Primary)
				return entity;
		}

		if (!view.empty())
			return *view.begin();

		return NullEntity;
	}

	void Scene::RemoveFromParent(Entity child)
	{
		if (!m_Registry.valid(child) || !m_Registry.all_of<HierarchyComponent>(child))
			return;

		auto& childHierarchy = m_Registry.get<HierarchyComponent>(child);
		const Entity parent = childHierarchy.Parent;
		if (parent != NullEntity && m_Registry.valid(parent) && m_Registry.all_of<HierarchyComponent>(parent))
		{
			auto& children = m_Registry.get<HierarchyComponent>(parent).Children;
			children.erase(std::remove(children.begin(), children.end(), child), children.end());
		}

		childHierarchy.Parent = NullEntity;
	}

	bool Scene::IsDescendantOf(Entity entity, Entity ancestor) const
	{
		Entity current = entity;
		while (current != NullEntity && m_Registry.valid(current))
		{
			if (current == ancestor)
				return true;

			if (!m_Registry.all_of<HierarchyComponent>(current))
				break;

			current = m_Registry.get<HierarchyComponent>(current).Parent;
		}

		return false;
	}
}
