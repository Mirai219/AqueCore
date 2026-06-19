#pragma once

#include <functional>
#include <memory>
#include <utility>

#ifdef AQC_PLATFORM_WINDOWS
	#ifdef AQC_BUILD_DLL
		#define AQC_API __declspec(dllexport)
	#elif defined(AQC_USE_DLL)
		#define AQC_API __declspec(dllimport)
	#else
		#define AQC_API
	#endif
#else
	#error AqueCore only supports Windows
#endif

#define BIT(x)	1 << x

#define BIND_EVENT_FN(fn) std::bind(&fn, this, std::placeholders::_1)

namespace AQC
{
	template<typename T>
	using Ref = std::shared_ptr<T>;

	template<typename T, typename... Args>
	constexpr Ref<T> CreateRef(Args&&... args)
	{
		return std::make_shared<T>(std::forward<Args>(args)...);
	}
}
