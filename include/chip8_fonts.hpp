#pragma once
#include <cstdint>
#include <array>
#include <algorithm>

namespace StarCHIP8
{
	namespace Fonts
	{
		using LoResFontChar = std::array<uint8_t, 5>;
		using HiResFontChar = std::array<uint8_t, 10>;

		using LoResFontData = std::array<LoResFontChar, 16>;
		using HiResFontData = std::array<HiResFontChar, 10>;

		consteval HiResFontData EmptyHiResFontData()
		{
			HiResFontData Fonts;
			HiResFontChar EmptyChar;
			std::fill(EmptyChar.begin(), EmptyChar.end(), 0);
			std::fill(Fonts.begin(), Fonts.end(), EmptyChar);
			return Fonts;
		}

		template <size_t count, bool hires>
		consteval std::array<uint16_t, count> CreateFontAddressTable(uint16_t start_address)
		{
			constexpr size_t multiplier = hires ? 10 : 5;
			std::array<uint16_t, count> table;
			for (size_t i = 0; i < count; ++i)
			{
				table[i] = start_address + (static_cast<uint16_t>(i) * multiplier);
			}
			return table;
		}
	}
}