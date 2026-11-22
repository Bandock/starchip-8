#pragma once
#include "chip8.hpp"

namespace StarCHIP8
{
	namespace CHIP8X
	{
		inline constexpr std::string CoreName = "CHIP-8X";
		inline constexpr Resolution DisplayResolution = CHIP8::DisplayResolution;
		inline constexpr uint16_t RefreshRate = CHIP8::RefreshRate;
		inline constexpr std::array<uint16_t, 16> LoResFontAddressTable = CHIP8::LoResFontAddressTable;

		inline constexpr uint16_t first_lores_font_address = LoResFontAddressTable[0];

		using ROMData = std::array<uint8_t, 4096 - 768>;

		template <Fonts::LoResFontData LoResFonts, Fonts::HiResFontData HiResFonts>
		class Core
		{
			public:
				Core() : PC(0x300), I(0x0000), SP(0x0000), delay_timer(0), sound_timer(0), ROM(nullptr), run_(false)
				{
					std::fill(RAM.begin(), RAM.end(), 0);
					memcpy(&RAM[first_lores_font_address], LoResFonts.data(), LoResFonts.size());
					std::fill(stack.begin(), stack.end(), 0);
					std::fill(V.begin(), V.end(), 0);
					std::fill(display.begin(), display.end(), 0);
					std::fill(key_status_1.begin(), key_status_1.end(), 0);
					std::fill(key_status_2.begin(), key_status_2.end(), 0);
				}

				~Core()
				{

				}

				void Reset()
				{
					PC = 0x300;
					I = 0x0000;
					SP = 0x0000;
					delay_timer = 0;
					sound_timer = 0;
					std::fill(RAM.begin(), RAM.end(), 0);
					memcpy(&RAM[first_lores_font_address], LoResFonts.data(), LoResFonts.size());
					if (ROM != nullptr)
					{
						memcpy(&RAM[0x300], ROM->data(), ROM->size());
					}
					std::fill(stack.begin(), stack.end(), 0);
					std::fill(V.begin(), V.end(), 0);
					std::fill(display.begin(), display.end(), 0);
					std::fill(key_status_1.begin(), key_status_1.end(), 0);
					std::fill(key_status_2.begin(), key_status_2.end(), 0);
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
			private:
				uint16_t PC;
				uint16_t I;
				uint16_t SP;
				std::array<uint16_t, 32> stack;
				std::array<uint8_t, 4096> RAM;
				std::array<uint8_t, 16> V;
				uint8_t delay_timer;
				uint8_t sound_timer;
				std::array<uint8_t, DisplayResolution.width* DisplayResolution.height> display;
				std::array<uint8_t, 0x10> key_status_1;
				std::array<uint8_t, 0x10> key_status_2;
				std::unique_ptr<ROMData> ROM;
				bool run_;
		};
	}
}