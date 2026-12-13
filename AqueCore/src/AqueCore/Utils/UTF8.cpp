#include "AqueCore/Utils/UTF8.h"

#include <cstddef>

namespace AQC
{
	namespace UTF8
	{
		std::vector<uint32_t> Decode(const std::string& text)
		{
			std::vector<uint32_t> codepoints;
			codepoints.reserve(text.size());

			std::size_t index = 0;
			while (index < text.size())
			{
				const unsigned char first = static_cast<unsigned char>(text[index]);

				uint32_t codepoint = 0;
				std::size_t continuationCount = 0;

				if (first < 0x80)
				{
					codepoint = first;
				}
				else if ((first & 0xE0) == 0xC0)
				{
					codepoint = first & 0x1F;
					continuationCount = 1;
				}
				else if ((first & 0xF0) == 0xE0)
				{
					codepoint = first & 0x0F;
					continuationCount = 2;
				}
				else if ((first & 0xF8) == 0xF0)
				{
					codepoint = first & 0x07;
					continuationCount = 3;
				}
				else
				{
					codepoints.push_back(0xFFFD);
					++index;
					continue;
				}

				if (index + continuationCount >= text.size())
				{
					codepoints.push_back(0xFFFD);
					break;
				}

				bool valid = true;
				for (std::size_t offset = 1; offset <= continuationCount; ++offset)
				{
					const unsigned char next = static_cast<unsigned char>(text[index + offset]);
					if ((next & 0xC0) != 0x80)
					{
						valid = false;
						break;
					}

					codepoint = (codepoint << 6) | (next & 0x3F);
				}

				if (!valid)
				{
					codepoints.push_back(0xFFFD);
					++index;
					continue;
				}

				const bool overlong =
					(continuationCount == 1 && codepoint < 0x80) ||
					(continuationCount == 2 && codepoint < 0x800) ||
					(continuationCount == 3 && codepoint < 0x10000);
				const bool surrogate = codepoint >= 0xD800 && codepoint <= 0xDFFF;

				if (overlong || surrogate || codepoint > 0x10FFFF)
					codepoints.push_back(0xFFFD);
				else
					codepoints.push_back(codepoint);

				index += continuationCount + 1;
			}

			return codepoints;
		}
	}
}
