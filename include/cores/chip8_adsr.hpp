#pragma once
#include "chip8.hpp"

namespace StarCHIP8
{
	namespace CHIP8_ADSR
	{
		using MachineAddressType = CHIP8::MachineAddressType;

		inline constexpr std::string CoreName = "CHIP-8 ADSR";
		inline constexpr bool UseAddressFlag = CHIP8::UseAddressFlag;
		inline constexpr MachineAddressType AddressFlag = CHIP8::AddressFlag;
		inline constexpr Resolution DisplayResolution = CHIP8::DisplayResolution;
		inline constexpr uint8_t KeypadCount = CHIP8::KeypadCount;
		inline constexpr uint8_t VoiceCount = CHIP8::VoiceCount;
		inline constexpr SoundGeneratorModel CoreSoundGeneratorModel = CHIP8::CoreSoundGeneratorModel;
		inline constexpr std::array<uint16_t, 16> LoResFontAddressTable = CHIP8::LoResFontAddressTable;

		inline constexpr uint16_t first_lores_font_address = CHIP8::first_lores_font_address;

		inline constexpr size_t MaximumROMSize = CHIP8::MaximumROMSize;
		using ROMData = CHIP8::ROMData;

		using MachinePaletteData = CHIP8::MachinePaletteData;

		template <Fonts::LoResFontData LoResFonts, Fonts::HiResFontData HiResFonts>
		class Core
		{
			public:
				Core() : ips_accumulator_(0), instructions_per_second_(RefreshRate * 10), instructions_left_in_frame_(instructions_per_second_ / RefreshRate),
				PC(0x200), I(0x0000), SP(0x0000), delay_timer_(0), sound_timer_(0), attack_timer_(0), decay_timer_(0), sustain_level_(255), run_(false), rom_loaded_(false),
				key_pressed_(false), ROM_(nullptr), display_interrupt_(false), wait_for_key_release_(false), sustain_(false),
				rng_engine(std::chrono::system_clock::now().time_since_epoch().count()), distrib(0, 255)
				{
					std::fill(RAM.begin(), RAM.end(), 0);
					memcpy(&RAM[first_lores_font_address], LoResFonts.data(), LoResFonts.size() * 5);
					std::fill(stack.begin(), stack.end(), 0);
					std::fill(V.begin(), V.end(), 0);
					std::fill(display_.begin(), display_.end(), 0);
					std::fill(key_status.begin(), key_status.end(), 0);
				}

				~Core()
				{

				}

				inline void Reset()
				{
					ips_accumulator_ = 0;
					instructions_left_in_frame_ = instructions_per_second_ / RefreshRate;
					PC = 0x200;
					I = 0x0000;
					SP = 0x0000;
					delay_timer_ = 0;
					sound_timer_ = 0;
					attack_timer_ = 0;
					decay_timer_ = 0;
					sustain_level_ = 255;
					sound_generator_.Reset();
					std::fill(RAM.begin(), RAM.end(), 0);
					memcpy(&RAM[first_lores_font_address], LoResFonts.data(), LoResFonts.size() * 5);
					if (ROM_ != nullptr)
					{
						memcpy(&RAM[0x200], ROM_->data(), ROM_->size());
					}
					std::fill(stack.begin(), stack.end(), 0);
					std::fill(V.begin(), V.end(), 0);
					std::fill(display_.begin(), display_.end(), 0);
					std::fill(key_status.begin(), key_status.end(), 0);
					display_interrupt_ = false;
					wait_for_key_release_ = false;
					sustain_ = false;
					rng_engine.seed(std::chrono::system_clock::now().time_since_epoch().count());
					distrib.reset();
				}

				inline uint16_t program_counter() const
				{
					return PC;
				}

				inline void program_counter(uint16_t address)
				{
					PC = (address & 0xFFF);
				}

				inline uint16_t read_from_address_register() const
				{
					return I;
				}

				inline void write_to_address_register(uint16_t address)
				{
					I = address;
				}

				inline void push_value_to_stack(uint16_t address)
				{
					if (SP < stack.size())
					{
						stack[SP] = (address & 0xFFF);
						++SP;
					}
					else
					{
						run(false);
					}
				}

				inline uint16_t pop_value_from_stack()
				{
					uint16_t value = 0;
					if (SP > 0)
					{
						--SP;
						value = stack[SP];
						stack[SP] = 0;
					}
					else
					{
						run(false);
					}
					return value;
				}

				inline uint16_t read_byte_from_RAM(size_t address) const
				{
					return RAM[address & 0xFFF];
				}

				inline void write_byte_to_RAM(size_t address, uint8_t value)
				{
					RAM[address & 0xFFF] = value;
				}

				inline uint8_t read_from_register(uint8_t reg) const
				{
					return V[reg & 0xF];
				}

				inline void write_to_register(uint8_t reg, uint8_t value)
				{
					V[reg & 0xF] = value;
				}

				inline void initialize_video()
				{
					std::fill(display_.begin(), display_.end(), 0);
				}

				inline uint8_t random()
				{
					return static_cast<uint8_t>(distrib(rng_engine));
				}

				inline void ips_accumulator(uint64_t value)
				{
					ips_accumulator_ = value;
				}

				inline uint64_t ips_accumulator() const
				{
					return ips_accumulator_;
				}

				inline void delay_timer(uint8_t timer)
				{
					delay_timer_ = timer;
				}

				inline uint8_t delay_timer() const
				{
					return delay_timer_;
				}

				inline void sound_timer(uint8_t timer)
				{
					sound_timer_ = timer;
				}

				inline uint8_t sound_timer()
				{
					return sound_timer_;
				}

				inline void attack_timer(uint8_t timer)
				{
					attack_timer_ = timer;
				}

				inline uint8_t attack_timer() const
				{
					return attack_timer_;
				}

				inline void decay_timer(uint8_t timer)
				{
					decay_timer_ = timer;
				}

				inline uint8_t decay_timer() const
				{
					return decay_timer_;
				}

				inline void sustain_level(uint8_t level)
				{
					sustain_level_ = level;
				}

				inline uint8_t sustain_level() const
				{
					return sustain_level_;
				}

				inline std::array<uint8_t, DisplayResolution.width* DisplayResolution.height>& display()
				{
					return display_;
				}

				inline bool draw_pixel(size_t addr, uint8_t value)
				{
					uint8_t tmp = display_[addr];
					display_[addr] ^= value;
					if (display_[addr] != tmp && display_[addr] == 0)
					{
						return true;
					}
					else
					{
						return false;
					}
				}

				inline void key(uint8_t key, bool press)
				{
					key_status[key] = static_cast<uint8_t>(press);
				}

				inline uint8_t key(uint8_t key) const
				{
					return key_status[key];
				}

				inline void key_pressed(uint8_t key)
				{
					key_pressed_ = key;
				}

				inline uint8_t key_pressed() const
				{
					return key_pressed_;
				}

				inline void instructions_per_second(uint32_t ips)
				{
					instructions_per_second_ = ips;
				}

				inline uint32_t instructions_per_second() const
				{
					return instructions_per_second_;
				}

				inline void instructions_left_in_frame(uint32_t instructions_left)
				{
					instructions_left_in_frame_ = instructions_left;
				}

				inline uint32_t instructions_left_in_frame() const
				{
					return instructions_left_in_frame_;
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
						if (!run_)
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

				inline void display_interrupt(bool interrupt)
				{
					display_interrupt_ = interrupt;
				}

				inline bool display_interrupt() const
				{
					return display_interrupt_;
				}

				inline void wait_for_key_release(bool wait)
				{
					wait_for_key_release_ = wait;
				}

				inline bool wait_for_key_release() const
				{
					return wait_for_key_release_;
				}

				inline void sustain(bool sustain)
				{
					sustain_ = sustain;
				}

				inline bool sustain() const
				{
					return sustain_;
				}

				inline constexpr MachinePaletteData palette() const
				{
					return palette_;
				}

				inline constexpr ToneGenerator<192000>& sound_generator()
				{
					return sound_generator_;
				}
			private:
				uint64_t ips_accumulator_;
				uint32_t instructions_per_second_;
				uint32_t instructions_left_in_frame_;
				uint16_t PC;
				uint16_t I;
				uint16_t SP;
				std::array<uint16_t, 32> stack;
				std::array<uint8_t, 4096> RAM;
				std::array<uint8_t, 16> V;
				uint8_t delay_timer_;
				uint8_t sound_timer_;
				uint8_t attack_timer_;
				uint8_t decay_timer_;
				uint8_t sustain_level_;
				std::array<uint8_t, DisplayResolution.width* DisplayResolution.height> display_;
				std::array<uint8_t, 16> key_status;
				uint8_t key_pressed_;
				std::unique_ptr<ROMData> ROM_;
				std::mt19937_64 rng_engine;
				std::uniform_int_distribution<uint16_t> distrib;
				const MachinePaletteData palette_ = {
					ColorData<uint8_t> { 0, 0, 0, 255 },
					ColorData<uint8_t> { 255, 255, 255, 255 }
				};
				ToneGenerator<192000> sound_generator_;
				bool run_;
				bool rom_loaded_;
				bool display_interrupt_;
				bool wait_for_key_release_;
				bool sustain_;
		};
	}
}