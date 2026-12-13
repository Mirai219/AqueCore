#include "AqueCore/Asset/AssetManager.h"

#include "AqueCore/Log.h"

#include <system_error>
#include <unordered_map>

namespace AQC
{
	static std::filesystem::path s_Root;
	static std::unordered_map<std::string, Ref<Texture2D>> s_Textures;
	static std::unordered_map<std::string, Ref<Font>> s_Fonts;

	void AssetManager::Init(const std::filesystem::path& root)
	{
		std::error_code error;
		s_Root = std::filesystem::absolute(root, error);
		if (error)
			s_Root = root;

		s_Textures.clear();
		s_Fonts.clear();
	}

	void AssetManager::Clear()
	{
		s_Textures.clear();
		s_Fonts.clear();
		s_Root.clear();
	}

	std::filesystem::path AssetManager::Resolve(const std::string& relativePath)
	{
		const std::filesystem::path path(relativePath);
		if (path.is_absolute())
			return path.lexically_normal();

		return (s_Root / path).lexically_normal();
	}

	std::string AssetManager::MakeRelative(const std::string& path)
	{
		if (path.empty() || s_Root.empty())
			return path;

		std::error_code error;
		const std::filesystem::path relative = std::filesystem::relative(path, s_Root, error);
		if (error)
			return path;

		return relative.generic_string();
	}

	Ref<Texture2D> AssetManager::LoadTexture(const std::string& relativePath)
	{
		const std::filesystem::path path = Resolve(relativePath);
		const std::string key = path.string();

		auto it = s_Textures.find(key);
		if (it != s_Textures.end())
			return it->second;

		Ref<Texture2D> texture = Texture2D::Create(key);
		s_Textures[key] = texture;
		return texture;
	}

	Ref<Font> AssetManager::LoadFont(const std::string& relativePath, float pixelHeight)
	{
		const std::string key = relativePath + "#" + std::to_string(pixelHeight);
		auto it = s_Fonts.find(key);
		if (it != s_Fonts.end())
			return it->second;

		Ref<Font> font = Font::Create(Resolve(relativePath).string(), pixelHeight);
		s_Fonts[key] = font;
		return font;
	}

	const std::filesystem::path& AssetManager::GetRoot()
	{
		return s_Root;
	}
}
