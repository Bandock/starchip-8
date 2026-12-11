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
		inline constexpr std::array<uint16_t, 16> LoResFontAddressTable = Fonts::CreateFontAddressTable<16, false>(0x000);

		inline constexpr uint16_t first_lores_font_address = LoResFontAddressTable[0];

		inline constexpr size_t MaximumROMSize = 4096 - 512;
		using ROMData = std::array<uint8_t, MaximumROMSize>;

		template <Fonts::LoResFontData LoResFonts, Fonts::HiResFontData HiResFonts>
		class Core
		{
			public:
				Core() : ips_accumulator(0), delay_accumulator(0), sound_accumulator(0), instructions_per_second_(600), PC(0x200), I(0x0000), SP(0x0000), delay_timer(0),
				sound_timer(0), ROM_(nullptr), run_(false), rom_loaded_(false)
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
					ips_accumulator = 0;
					delay_accumulator = 0;
					sound_accumulator = 0;
					PC = 0x200;
					I = 0x0000;
					SP = 0x0000;
					delay_timer = 0;
					sound_timer = 0;
					std::fill(RAM.begin(), RAM.end(), 0);
					memcpy(&RAM[first_lores_font_address], LoResFonts.data(), LoResFonts.size());
					if (ROM_ != nullptr)
					{
						memcpy(&RAM[0x200], ROM_->data(), ROM_->size());
					}
					std::fill(stack.begin(), stack.end(), 0);
					std::fill(V.begin(), V.end(), 0);
					std::fill(display.begin(), display.end(), 0);
					std::fill(key_status.begin(), key_status.end(), 0);
				}

				inline void key(uint8_t key, bool press)
				{
					key_status[key] = static_cast<uint8_t>(press);
				}

				inline void instructions_per_second(uint32_t ips)
				{
					instructions_per_second_ = ips;
				}

				inline uint32_t instructions_per_second() const
				{
					return instructions_per_second_;
				}

				inline void ROM(std::unique_ptr<ROMData>&& NewROM)
				{
					ROM_ = std::move(NewROM);
					rom_loaded_ = true;
					run_ = false;
					Reset();
				}

				inline void run(bool run)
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

				inline bool run() const
				{
					return run_;
				}

				inline bool rom_loaded() const
				{
					return rom_loaded_;
				}
			private:
				uint64_t ips_accumulator;
				uint64_t delay_accumulator;
				uint64_t sound_accumulator;
				uint32_t instructions_per_second_;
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
				std::unique_ptr<ROMData> ROM_;
				bool run_;
				bool rom_loaded_;
		};
	}
}