#pragma once

#include "AqueCore/Core.h"
#include "AqueCore/Renderer/Font.h"
#include "AqueCore/Renderer/Texture.h"

#include <filesystem>
#include <string>

namespace AQC
{
	class AssetManager
	{
	public:
		static void Init(const std::filesystem::path& root);
		static void Clear();

		static Ref<Texture2D> LoadTexture(const std::string& relativePath);
		static Ref<Font> LoadFont(const std::string& relativePath, float pixelHeight);

		static std::filesystem::path Resolve(const std::string& relativePath);
		static std::string MakeRelative(const std::string& path);
		static const std::filesystem::path& GetRoot();
	};
}
