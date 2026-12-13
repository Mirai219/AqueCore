#include "AqueCore/Scene/SceneSerializer.h"

#include "AqueCore/Asset/AssetManager.h"
#include "AqueCore/Log.h"
#include "AqueCore/Renderer/Font.h"
#include "AqueCore/Scene/Components/CameraComponent.h"
#include "AqueCore/Scene/Components/SpriteRendererComponent.h"
#include "AqueCore/Scene/Components/TagComponent.h"
#include "AqueCore/Scene/Components/TextComponent.h"
#include "AqueCore/Scene/Components/TransformComponent.h"

#include <nlohmann/json.hpp>

#include <filesystem>
#include <fstream>
#include <unordered_map>
#include <utility>
#include <vector>

namespace AQC
{
	namespace
	{
		using json = nlohmann::json;

		json ToJson(const glm::vec2& value)
		{
			return json::array({ value.x, value.y });
		}

		json ToJson(const glm::vec3& value)
		{
			return json::array({ value.x, value.y, value.z });
		}

		json ToJson(const glm::vec4& value)
		{
			return json::array({ value.x, value.y, value.z, value.w });
		}

		glm::vec2 ToVec2(const json& value)
		{
			return glm::vec2(value.at(0).get<float>(), value.at(1).get<float>());
		}

		glm::vec3 ToVec3(const json& value)
		{
			return glm::vec3(
				value.at(0).get<float>(),
				value.at(1).get<float>(),
				value.at(2).get<float>()
			);
		}

		glm::vec4 ToVec4(const json& value)
		{
			return glm::vec4(
				value.at(0).get<float>(),
				value.at(1).get<float>(),
				value.at(2).get<float>(),
				value.at(3).get<float>()
			);
		}

		std::string TexturePath(const Ref<Texture2D>& texture)
		{
			return texture ? AssetManager::MakeRelative(texture->GetPath()) : std::string();
		}

		std::string FontPath(const Ref<Font>& font)
		{
			return font ? AssetManager::MakeRelative(font->GetPath()) : std::string();
		}

		json SerializeTransform(const TransformComponent& transform)
		{
			json data;
			data["translation"] = ToJson(transform.Translation);
			data["rotation"] = ToJson(transform.Rotation);
			data["scale"] = ToJson(transform.Scale);
			return data;
		}

		json SerializeSpriteRenderer(const SpriteRendererComponent& sprite)
		{
			json data;
			data["texture"] = TexturePath(sprite.Texture);
			data["size"] = ToJson(sprite.Size);
			data["color"] = ToJson(sprite.Color);
			data["tiling"] = sprite.Tiling;
			data["sortingOrder"] = sprite.SortingOrder;
			return data;
		}

		json SerializeCamera(const CameraComponent& camera)
		{
			json data;
			data["projection"] = camera.Projection == CameraProjection::Orthographic
				? "Orthographic"
				: "Perspective";
			data["orthographicSize"] = camera.OrthographicSize;
			data["perspectiveFOV"] = camera.PerspectiveFOV;
			data["nearClip"] = camera.NearClip;
			data["farClip"] = camera.FarClip;
			data["primary"] = camera.Primary;
			data["clearColor"] = ToJson(camera.ClearColor);
			return data;
		}

		json SerializeText(const TextComponent& text)
		{
			json data;
			data["font"] = FontPath(text.Font);
			data["fontPixelHeight"] = text.Font ? text.Font->GetPixelHeight() : 0.0f;
			data["text"] = text.Text;
			data["color"] = ToJson(text.Color);
			data["scale"] = text.Scale;
			data["maxWidth"] = text.MaxWidth;
			data["lineSpacing"] = text.LineSpacing;
			data["sortingOrder"] = text.SortingOrder;
			return data;
		}

		json SerializeEntity(const Scene& scene, Entity entity)
		{
			const auto& registry = scene.GetRegistry();

			json data;
			data["id"] = static_cast<uint64_t>(entt::to_integral(entity));
			data["name"] = registry.all_of<TagComponent>(entity)
				? registry.get<TagComponent>(entity).Tag
				: std::string("Entity");

			const Entity parent = registry.all_of<HierarchyComponent>(entity)
				? registry.get<HierarchyComponent>(entity).Parent
				: NullEntity;
			if (parent == NullEntity)
				data["parent"] = nullptr;
			else
				data["parent"] = static_cast<uint64_t>(entt::to_integral(parent));

			data["components"] = json::array();

			if (registry.all_of<TransformComponent>(entity))
			{
				data["components"].push_back({
					{ "type", "Transform" },
					{ "data", SerializeTransform(registry.get<TransformComponent>(entity)) }
				});
			}

			if (registry.all_of<SpriteRendererComponent>(entity))
			{
				data["components"].push_back({
					{ "type", "SpriteRenderer" },
					{ "data", SerializeSpriteRenderer(registry.get<SpriteRendererComponent>(entity)) }
				});
			}

			if (registry.all_of<CameraComponent>(entity))
			{
				data["components"].push_back({
					{ "type", "Camera" },
					{ "data", SerializeCamera(registry.get<CameraComponent>(entity)) }
				});
			}

			if (registry.all_of<TextComponent>(entity))
			{
				data["components"].push_back({
					{ "type", "Text" },
					{ "data", SerializeText(registry.get<TextComponent>(entity)) }
				});
			}

			return data;
		}

		void DeserializeTransform(TransformComponent& transform, const json& data)
		{
			transform.Translation = ToVec3(data.at("translation"));
			transform.Rotation = ToVec3(data.at("rotation"));
			transform.Scale = ToVec3(data.at("scale"));
		}

		void DeserializeSpriteRenderer(SpriteRendererComponent& sprite, const json& data)
		{
			sprite.Size = ToVec2(data.at("size"));
			sprite.Color = ToVec4(data.at("color"));
			sprite.Tiling = data.value("tiling", 1.0f);
			sprite.SortingOrder = data.value("sortingOrder", 0);

			const std::string texturePath = data.value("texture", std::string());
			sprite.Texture = texturePath.empty() ? nullptr : AssetManager::LoadTexture(texturePath);
		}

		void DeserializeCamera(CameraComponent& camera, const json& data)
		{
			const std::string projection = data.value("projection", std::string("Orthographic"));
			camera.Projection = projection == "Perspective"
				? CameraProjection::Perspective
				: CameraProjection::Orthographic;
			camera.OrthographicSize = data.value("orthographicSize", 540.0f);
			camera.PerspectiveFOV = data.value("perspectiveFOV", 45.0f);
			camera.NearClip = data.value("nearClip", 0.1f);
			camera.FarClip = data.value("farClip", 5000.0f);
			camera.Primary = data.value("primary", true);
			camera.ClearColor = data.contains("clearColor")
				? ToVec4(data.at("clearColor"))
				: glm::vec4(0.0f, 0.0f, 0.0f, 1.0f);
		}

		void DeserializeText(TextComponent& text, const json& data)
		{
			const std::string fontPath = data.value("font", std::string());
			const float pixelHeight = data.value("fontPixelHeight", 48.0f);
			if (!fontPath.empty())
			{
				text.Font = AssetManager::LoadFont(fontPath, pixelHeight);
			}

			text.Text = data.value("text", std::string());
			text.Color = data.contains("color")
				? ToVec4(data.at("color"))
				: glm::vec4(1.0f);
			text.Scale = data.value("scale", 1.0f);
			text.MaxWidth = data.value("maxWidth", 1500.0f);
			text.LineSpacing = data.value("lineSpacing", 8.0f);
			text.SortingOrder = data.value("sortingOrder", 10);
		}
	}

	bool SceneSerializer::Serialize(const Scene& scene, const std::string& path)
	{
		json root;
		root["version"] = 1;
		root["entities"] = json::array();

		for (Entity entity : scene.GetEntities())
			root["entities"].push_back(SerializeEntity(scene, entity));

		std::error_code error;
		const std::filesystem::path filePath(path);
		if (filePath.has_parent_path())
			std::filesystem::create_directories(filePath.parent_path(), error);

		std::ofstream output(path);
		if (!output)
		{
			AQC_CORE_ERROR("Failed to save scene '{0}'", path);
			return false;
		}

		output << root.dump(2);
		AQC_CORE_INFO("Saved scene '{0}' with {1} entities", path, root["entities"].size());
		return true;
	}

	bool SceneSerializer::Deserialize(Scene& scene, const std::string& path)
	{
		std::ifstream input(path);
		if (!input)
		{
			AQC_CORE_ERROR("Failed to open scene '{0}'", path);
			return false;
		}

		try
		{
			json root;
			input >> root;

			const int version = root.value("version", 0);
			if (version != 1)
			{
				AQC_CORE_ERROR("Unsupported scene version {0} in '{1}'", version, path);
				return false;
			}

			scene.Clear();

			std::unordered_map<uint64_t, Entity> entities;
			std::vector<std::pair<Entity, uint64_t>> parents;

			for (const json& entityData : root.at("entities"))
			{
				const uint64_t savedID = entityData.value("id", uint64_t(0));
				const std::string name = entityData.value("name", std::string("Entity"));
				Entity entity = scene.CreateEntity(name);
				entities[savedID] = entity;

				for (const json& component : entityData.at("components"))
				{
					const std::string type = component.value("type", std::string());
					const json& data = component.at("data");

					if (type == "Transform")
					{
						auto& transform = scene.AddComponent<TransformComponent>(entity);
						DeserializeTransform(transform, data);
					}
					else if (type == "SpriteRenderer")
					{
						auto& sprite = scene.AddComponent<SpriteRendererComponent>(entity);
						DeserializeSpriteRenderer(sprite, data);
					}
					else if (type == "Camera")
					{
						auto& camera = scene.AddComponent<CameraComponent>(entity);
						DeserializeCamera(camera, data);
					}
					else if (type == "Text")
					{
						auto& text = scene.AddComponent<TextComponent>(entity);
						DeserializeText(text, data);
					}
					else
					{
						AQC_CORE_WARN("Skipping unknown component '{0}'", type);
					}
				}

				if (entityData.contains("parent") && !entityData["parent"].is_null())
					parents.emplace_back(entity, entityData["parent"].get<uint64_t>());
			}

			for (const auto& [child, parentID] : parents)
			{
				auto it = entities.find(parentID);
				if (it != entities.end())
					scene.SetParent(child, it->second);
				else
					AQC_CORE_WARN("Scene entity references a missing parent ID {0}", parentID);
			}

			AQC_CORE_INFO("Loaded scene '{0}' with {1} entities", path, scene.GetEntities().size());
			return true;
		}
		catch (const std::exception& error)
		{
			AQC_CORE_ERROR("Failed to parse scene '{0}': {1}", path, error.what());
			return false;
		}
	}
}
