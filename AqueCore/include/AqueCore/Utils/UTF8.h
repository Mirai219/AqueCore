#pragma once

#include <cstdint>
#include <string>
#include <vector>

namespace AQC
{
	namespace UTF8
	{
		// Decodes a UTF-8 string into Unicode codepoints. Invalid sequences are
		// replaced with U+FFFD.
		std::vector<uint32_t> Decode(const std::string& text);
	}
}
