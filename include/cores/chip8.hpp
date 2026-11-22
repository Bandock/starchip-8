#pragma once
#include "core_base.hpp"
#include "chip8_fonts.hpp"
#include <cstdint>
#include <cstring>
#include <string>
#include <array>
#include <memory>

namespace StarCHIP8
{
	namespace CHIP8
	{
		inline constexpr std::string CoreName = "CHIP-8";
		inline constexpr Resolution DisplayResolution = { 64, 32 };
		inline constexpr uint16_t RefreshRate = 60;
		inline constexpr std::array<uint16_t, 16> LoResFontAddressTable = Fonts::CreateFontAddressTable<16, false>(0x000);

		inline constexpr uint16_t first_lores_font_address = LoResFontAddressTable[0];

		using ROMData = std::array<uint8_t, 4096 - 512>;

		template <Fonts::LoResFontData LoResFonts, Fonts::HiResFontData HiResFonts>
		class Core
		{
			public:
				Core() : PC(0x200), I(0x0000), SP(0x0000), delay_timer(0), sound_timer(0), ROM(nullptr), run_(false)
				{
					std::fill(RAM.begin(), RAM.end(), 0);
					memcpy(&RAM[first_lores_font_address], LoResFonts.data(), LoResFonts.size());
					std::fill(stack.begin(), stack.end(), 0);
					std::fill(V.begin(), V.end(), 0);
					std::fill(display.begin(), display.end(), 0);
					std::fill(key_status.begin(), key_status.end(), 0);
				}

				~Core()
				{

				}

				inline void Reset()
				{
					PC = 0x200;
					I = 0x0000;
					SP = 0x0000;
					delay_timer = 0;
					sound_timer = 0;
					std::fill(RAM.begin(), RAM.end(), 0);
					memcpy(&RAM[first_lores_font_address], LoResFonts.data(), LoResFonts.size());
					if (ROM != nullptr)
					{
						memcpy(&RAM[0x200], ROM->data(), ROM->size());
					}
					std::fill(stack.begin(), stack.end(), 0);
					std::fill(V.begin(), V.end(), 0);
					std::fill(display.begin(), display.end(), 0);
					std::fill(key_status.begin(), key_status.end(), 0);
				}

				void run(bool run)
				{
					if (run_ != run)
					{
						run_ = run;
						if (!run)
						{
							Reset();
						}
					}
				}

				bool run() const
				{
					return run_;
				}
			private:
				uint16_t PC;
				uint16_t I;
				uint16_t SP;
				std::array<uint16_t, 32> stack;
				std::array<uint8_t, 4096> RAM;
				std::array<uint8_t, 16> V;
				uint8_t delay_timer;
				uint8_t sound_timer;
				std::array<uint8_t, DisplayResolution.width * DisplayResolution.height> display;
				std::array<uint8_t, 0x10> key_status;
				std::unique_ptr<ROMData> ROM;
				bool run_;
		};
	}
}