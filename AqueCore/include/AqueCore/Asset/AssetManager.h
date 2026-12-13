#pragma once

#include "AqueCore/Core.h"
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

		static std::filesystem::path Resolve(const std::string& relativePath);
		static const std::filesystem::path& GetRoot();
	};
}
