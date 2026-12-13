#pragma once

#include "AqueCore/Core.h"

#include <string>

namespace AQC
{
	class Shader
	{
	public:
		virtual ~Shader() = default;

		virtual void Bind() const = 0;
		virtual void Unbind() const = 0;

		virtual void SetInt(const std::string& name, int value) = 0;
		virtual void SetFloat(const std::string& name, float value) = 0;
		virtual void SetFloat2(const std::string& name, float x, float y) = 0;
		virtual void SetFloat4(const std::string& name, float x, float y, float z, float w) = 0;
		virtual void SetMat4(const std::string& name, const float* value) = 0;

		static Ref<Shader> Create(const std::string& vertexSrc, const std::string& fragmentSrc);
	};
}
