#pragma once
#include "../chip8_fonts.hpp"

namespace StarCHIP8
{
	namespace Fonts
	{
		namespace VIP
		{
			constexpr LoResFontData LoResFonts = {
				LoResFontChar // 0
				{
					0b11110000,
					0b10010000,
					0b10010000,
					0b10010000,
					0b11110000
				},
				LoResFontChar // 1
				{
					0b01100000,
					0b00100000,
					0b00100000,
					0b00100000,
					0b01110000
				},
				LoResFontChar // 2
				{
					0b11110000,
					0b00010000,
					0b11110000,
					0b10000000,
					0b11110000
				},
				LoResFontChar // 3
				{
					0b11110000,
					0b00010000,
					0b11110000,
					0b00010000,
					0b11110000
				},
				LoResFontChar // 4
				{
					0b10100000,
					0b10100000,
					0b11110000,
					0b00100000,
					0b00100000
				},
				LoResFontChar // 5
				{
					0b11110000,
					0b10000000,
					0b11110000,
					0b00010000,
					0b11110000
				},
				LoResFontChar // 6
				{
					0b11110000,
					0b10000000,
					0b11110000,
					0b10010000,
					0b11110000
				},
				LoResFontChar // 7
				{
					0b11110000,
					0b00010000,
					0b00010000,
					0b00010000,
					0b00010000
				},
				LoResFontChar // 8
				{
					0b11110000,
					0b10010000,
					0b11110000,
					0b10010000,
					0b11110000
				},
				LoResFontChar // 9
				{
					0b11110000,
					0b10010000,
					0b11110000,
					0b00010000,
					0b11110000
				},
				LoResFontChar // A
				{
					0b11110000,
					0b10010000,
					0b11110000,
					0b10010000,
					0b10010000
				},
				LoResFontChar // B
				{
					0b11110000,
					0b01010000,
					0b01110000,
					0b01010000,
					0b11110000
				},
				LoResFontChar // C
				{
					0b11110000,
					0b10000000,
					0b10000000,
					0b10000000,
					0b11110000,
				},
				LoResFontChar // D
				{
					0b11110000,
					0b01010000,
					0b01010000,
					0b01010000,
					0b11110000
				},
				LoResFontChar // E
				{
					0b11110000,
					0b10000000,
					0b11110000,
					0b10000000,
					0b11110000
				},
				LoResFontChar // F
				{
					0b11110000,
					0b10000000,
					0b11110000,
					0b10000000,
					0b10000000
				}
			};

			constexpr HiResFontData HiResFonts = EmptyHiResFontData(); // Necessary when used with certain cores/extensions.
		}
	}
}