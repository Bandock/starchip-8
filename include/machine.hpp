#pragma once

#include "timing.hpp"
#include "current_core.hpp"
#include "audio.hpp"
#include <chrono>
#include <concepts>

namespace StarCHIP8
{
	template <typename T>
	concept HasStackAccess = requires(T obj)
	{
		{ obj.push_value_to_stack(0x000u) };
		{ obj.pop_value_from_stack() } -> std::convertible_to<uint32_t>;
	};

	template <typename T>
	concept HasRAMAccess = requires(T obj)
	{
		{ obj.read_byte_from_RAM(0x200u) } -> std::convertible_to<uint32_t>;
		{ obj.write_byte_to_RAM(0x200u, 0x00u) };
	};

	template <typename T>
	concept HasRegisterAccess = requires(T obj)
	{
		{ obj.read_from_register(0u) } -> std::convertible_to<uint8_t>;
		{ obj.write_to_register(0u, 0u) };
	};

	template <typename T>
	concept HasAddressRegisterAccess = requires(T obj)
	{
		{ obj.read_from_address_register() } -> std::convertible_to<uint32_t>;
		{ obj.write_to_address_register(0x000u) };
	};

	template <typename T>
	concept HasInstructionsPerSecondAccumulator = requires(T obj)
	{
		{ obj.ips_accumulator() } -> std::convertible_to<uint64_t>;
		{ obj.ips_accumulator(0ull) };
	};

	template <typename T>
	concept HasInstructionsPerSecond = requires(T obj)
	{
		{ obj.instructions_per_second() } -> std::convertible_to<uint64_t>;
	};

	template <typename T>
	concept HasInstructionsLeftInFrame = requires(T obj)
	{
		{ obj.instructions_left_in_frame(0u) };
		{ obj.instructions_left_in_frame() } -> std::convertible_to<uint32_t>;
	};

	template <typename T>
	concept HasProgramCounter = requires(T obj)
	{
		{ obj.program_counter() } -> std::convertible_to<uint32_t>;
		{ obj.program_counter(0x200u) };
	};

	template <typename T>
	concept HasDelayTimer = requires(T obj)
	{
		{ obj.delay_timer() } -> std::convertible_to<uint8_t>;
		{ obj.delay_timer(0u) };
	};

	template <typename T>
	concept HasDraw = requires(T obj)
	{
		{ obj.draw_pixel(0ull, 0u) };
	};

	template <typename T>
	concept HasSingleVoiceSoundTimer = requires(T obj)
	{
		{ obj.sound_timer() } -> std::convertible_to<uint8_t>;
		{ obj.sound_timer(0u) };
	};

	template <typename T>
	concept HasMultiVoiceSoundTimer = requires(T obj)
	{
		{ obj.sound_timer(0u) } -> std::convertible_to<uint8_t>;
		{ obj.sound_timer(0u, 0u) };
	};

	template <typename T>
	concept HasSingleVoiceAttackTimer = requires(T obj)
	{
		{ obj.attack_timer() } -> std::convertible_to<uint8_t>;
		{ obj.attack_timer(0u) };
	};

	template <typename T>
	concept HasSingleVoiceDecayTimer = requires(T obj)
	{
		{ obj.decay_timer() } -> std::convertible_to<uint8_t>;
		{ obj.decay_timer(0u) };
	};

	template <typename T>
	concept HasSingleVoiceSustainLevel = requires(T obj)
	{
		{ obj.sustain_level() } -> std::convertible_to<uint8_t>;
		{ obj.sustain_level(0u) };
	};

	template <typename T>
	concept HasRun = requires(T obj)
	{
		{ obj.run() } -> std::convertible_to<bool>;
		{ obj.run(true) };
	};

	template <typename T>
	concept HasInitializeVideo = requires(T obj)
	{
		{ obj.initialize_video() };
	};

	template <typename T>
	concept HasRandom = requires(T obj)
	{
		{ obj.random() } -> std::convertible_to<uint8_t>;
	};

	template <typename T>
	concept HasDisplayInterrupt = requires(T obj)
	{
		{ obj.display_interrupt(false) };
		{ obj.display_interrupt() } -> std::convertible_to<bool>;
	};

	template <typename T>
	concept HasOneKeypad = requires(T obj)
	{
		{ obj.key(0u, false) };
		{ obj.key(0u) } -> std::convertible_to<uint8_t>;
		{ obj.key_pressed(0u) };
		{ obj.key_pressed() } -> std::convertible_to<uint8_t>;
		{ obj.wait_for_key_release(false) };
		{ obj.wait_for_key_release() } -> std::convertible_to<bool>;
	};

	template <typename T>
	concept HasTwoKeypads = requires(T obj)
	{
		{ obj.key(0u, 0u, false) };
		{ obj.key(0u, 0u) } -> std::convertible_to<uint8_t>;
		{ obj.key_pressed(0u, 0u) };
		{ obj.key_pressed(0u) } -> std::convertible_to<uint8_t>;
		{ obj.wait_for_key_release(0u, false) };
		{ obj.wait_for_key_release(0u) } -> std::convertible_to<bool>;
	};

	template <typename T>
	concept HasPlane = requires(T obj)
	{
		{ obj.plane(0u) };
		{ obj.plane() } -> std::convertible_to<uint8_t>;
	};

	template <typename T, uint32_t sample_rate>
	concept HasToneSoundGenerator = requires(T obj)
	{
		{ obj.sound_generator() } -> std::convertible_to<ToneGenerator<sample_rate> &>;
	};

	template <typename CoreType, uint32_t sample_rate> requires HasToneSoundGenerator<CoreType, sample_rate>
	inline ToneGenerator<sample_rate>& get_sound_generator(CoreType& Machine)
	{
		return Machine.sound_generator();
	}

	template <typename CoreType> requires HasSustain<CoreType>
	inline void set_sustain(CoreType& Machine, bool sustain)
	{
		Machine.sustain(sustain);
		if constexpr (CoreSoundGeneratorModel == SoundGeneratorModel::Tone)
		{
			ToneGenerator<192000>& sound_generator = get_sound_generator<CoreType, 192000>(Machine);
			sound_generator.sustain(sustain);
		}
	}

	template <typename CoreType>
	inline void set_sustain(CoreType& Machine, bool sustain)
	{
		return false;
	}

	template <typename CoreType> requires HasSustain<CoreType>
	inline bool get_sustain(const CoreType& Machine)
	{
		return Machine.sustain();
	}

	template <typename CoreType>
	inline bool get_sustain(const CoreType& Machine)
	{
		return false;
	}

	template <typename CoreType> requires HasSingleVoiceSoundTimer<CoreType>
	inline void set_sound_timer(CoreType& Machine, uint8_t value)
	{
		Machine.sound_timer(value);
	}

	template <typename CoreType> requires HasMultiVoiceSoundTimer<CoreType>
	inline void set_sound_timer(CoreType& Machine, uint8_t voice, uint8_t value)
	{
		Machine.sound_timer(voice, value);
	}

	template <typename CoreType> requires HasSingleVoiceAttackTimer<CoreType>
	inline void set_attack_timer(CoreType& Machine, uint8_t value)
	{
		Machine.attack_timer(value);
	}

	template <typename CoreType> requires HasSingleVoiceAttackTimer<CoreType>
	inline uint8_t get_attack_timer(CoreType& Machine)
	{
		return Machine.attack_timer();
	}

	template <typename CoreType> requires HasSingleVoiceDecayTimer<CoreType>
	inline void set_decay_timer(CoreType& Machine, uint8_t value)
	{
		Machine.decay_timer(value);
	}

	template <typename CoreType> requires HasSingleVoiceDecayTimer<CoreType>
	inline uint8_t get_decay_timer(CoreType& Machine)
	{
		return Machine.decay_timer();
	}

	template <typename CoreType> requires HasDelayTimer<CoreType>
	inline void delay_timer_tick(CoreType& Machine)
	{
		uint8_t delay_timer = Machine.delay_timer();
		if (delay_timer > 0)
		{
			Machine.delay_timer(delay_timer - 1);
		}
	}

	template <typename CoreType> requires HasSingleVoiceSoundTimer<CoreType>
	inline void sound_timer_tick(CoreType& Machine, std::array<AudioStream, VoiceCount> &VoiceAudioStreams, float main_volume)
	{
		constexpr size_t frame_sample_count = GetSamplesFromTargetFPS(192000, RefreshRate);
		if constexpr (!MachineCoreFeature.ADSR_Support)
		{
			uint8_t sound_timer = Machine.sound_timer();
			if (sound_timer > 0)
			{
				Machine.sound_timer(sound_timer - 1);
			}
			for (size_t i = 0; i < VoiceAudioStreams.size(); ++i)
			{
				FloatStereoAudioFrame<frame_sample_count> CurrentFrame;
				constexpr size_t buffer_max = CurrentFrame.size() * sizeof(FloatStereoAudioSample) * 2;
				if constexpr (CoreSoundGeneratorModel == SoundGeneratorModel::Tone)
				{
					ToneGenerator<192000>& sound_generator = get_sound_generator<CoreType, 192000>(Machine);
					generate_frame<ToneGenerator<192000>, FloatStereoAudioFrame<frame_sample_count>, SoundGeneratorModel::Tone>(sound_generator, CurrentFrame, 0, main_volume);
				}
				if (SDL_GetAudioStreamQueued(VoiceAudioStreams[i].get()) <= buffer_max)
				{
					SDL_PutAudioStreamData(VoiceAudioStreams[i].get(), CurrentFrame.data(), CurrentFrame.size() * sizeof(FloatStereoAudioSample));
				}
			}
		}
		else
		{
			if constexpr (CoreSoundGeneratorModel == SoundGeneratorModel::Tone)
			{
				ToneGenerator<192000>& sound_generator = get_sound_generator<CoreType, 192000>(Machine);
				switch (sound_generator.adsr_state())
				{
					case ADSR_State::Attack:
					{
						uint8_t attack_timer = get_attack_timer(Machine);
						if (attack_timer > 0)
						{
							set_attack_timer(Machine, attack_timer - 1);
						}
						break;
					}
					case ADSR_State::Decay:
					{
						uint8_t decay_timer = get_decay_timer(Machine);
						if (decay_timer > 0)
						{
							set_decay_timer(Machine, decay_timer - 1);
						}
						break;
					}
					case ADSR_State::Release:
					{
						uint8_t sound_timer = Machine.sound_timer();
						if (sound_timer > 0 && !get_sustain(Machine))
						{
							Machine.sound_timer(sound_timer - 1);
						}
						break;
					}
				}
				for (size_t i = 0; i < VoiceAudioStreams.size(); ++i)
				{
					FloatStereoAudioFrame<frame_sample_count> CurrentFrame;
					constexpr size_t buffer_max = CurrentFrame.size() * sizeof(FloatStereoAudioSample) * 2;
					generate_frame<ToneGenerator<192000>, FloatStereoAudioFrame<frame_sample_count>, SoundGeneratorModel::Tone>(sound_generator, CurrentFrame, 0, main_volume);
					if (SDL_GetAudioStreamQueued(VoiceAudioStreams[i].get()) <= buffer_max)
					{
						SDL_PutAudioStreamData(VoiceAudioStreams[i].get(), CurrentFrame.data(), CurrentFrame.size() * sizeof(FloatStereoAudioSample));
					}
				}
			}
		}
	}

	template <typename CoreType> requires HasMultiVoiceSoundTimer<CoreType>
	inline void sound_timer_tick(CoreType& Machine)
	{
	}

	template <typename CoreType> requires HasOneKeypad<CoreType>
	inline void set_key_status(CoreType& Machine, uint8_t key, bool pressed)
	{
		if constexpr (!MachineCoreModifier.VIP_Key_Handling)
		{
			Machine.key(key, pressed);
		}
		else
		{
			for (uint8_t i = 0x0; i <= 0xF; ++i)
			{
				Machine.key(i, i != key ? false : pressed);
			}
		}
	}

	template <typename CoreType>
	inline void set_key_status(CoreType& Machine, uint8_t key, bool pressed)
	{

	}

	template <typename CoreType> requires HasTwoKeypads<CoreType>
	inline void set_key_status(CoreType& Machine, uint8_t keypad, uint8_t key, bool pressed)
	{
		Machine.key(keypad, key, pressed);
	}

	template <typename CoreType>
	inline void set_key_status(CoreType& Machine, uint8_t keypad, uint8_t key, bool pressed)
	{

	}

	template <typename CoreType> requires HasOneKeypad<CoreType>
	inline uint8_t get_key_status(const CoreType& Machine, uint8_t key)
	{
		return Machine.key(key);
	}

	template <typename CoreType>
	inline uint8_t get_key_status(const CoreType& Machine, uint8_t key)
	{
		return false;
	}

	template <typename CoreType> requires HasTwoKeypads<CoreType>
	inline uint8_t get_key_status(const CoreType& Machine, uint8_t keypad, uint8_t key)
	{
		return Machine.key(keypad, key);
	}

	template <typename CoreType>
	inline uint8_t get_key_status(const CoreType& Machine, uint8_t keypad, uint8_t key)
	{
		return false;
	}

	template <typename CoreType> requires HasOneKeypad<CoreType>
	inline void set_key_pressed(CoreType& Machine, uint8_t key)
	{
		Machine.key_pressed(key);
	}

	template <typename CoreType>
	inline void set_key_pressed(CoreType& Machine, uint8_t key)
	{

	}

	template <typename CoreType> requires HasTwoKeypads<CoreType>
	inline void set_key_pressed(CoreType& Machine, uint8_t keypad, uint8_t key)
	{
		Machine.key_pressed(keypad, key);
	}

	template <typename CoreType>
	inline void set_key_pressed(CoreType& Machine, uint8_t keypad, uint8_t key)
	{
		
	}

	template <typename CoreType> requires HasOneKeypad<CoreType>
	inline uint8_t get_key_pressed(const CoreType& Machine)
	{
		return Machine.key_pressed();
	}

	template <typename CoreType>
	inline uint8_t get_key_pressed(const CoreType& Machine)
	{
		return 0x0;
	}

	template <typename CoreType> requires HasTwoKeypads<CoreType>
	inline uint8_t get_key_pressed(const CoreType& Machine, uint8_t keypad)
	{
		return Machine.key_pressed(keypad);
	}

	template <typename CoreType>
	inline uint8_t get_key_pressed(const CoreType& Machine, uint8_t keypad)
	{
		return 0x0;
	}

	template <typename CoreType> requires HasOneKeypad<CoreType>
	inline void set_wait_for_key_release(CoreType& Machine, bool wait)
	{
		Machine.wait_for_key_release(wait);
	}

	template <typename CoreType>
	inline void set_wait_for_key_release(CoreType& Machine, bool wait)
	{

	}

	template <typename CoreType> requires HasTwoKeypads<CoreType>
	inline void set_wait_for_key_release(CoreType& Machine, uint8_t keypad, bool wait)
	{
		Machine.wait_for_key_release(keypad, wait);
	}

	template <typename CoreType>
	inline void set_wait_for_key_release(CoreType& Machine, uint8_t keypad, bool wait)
	{

	}

	template <typename CoreType> requires HasOneKeypad<CoreType>
	inline bool get_wait_for_key_release(const CoreType& Machine)
	{
		return Machine.wait_for_key_release();
	}

	template <typename CoreType>
	inline bool get_wait_for_key_release(const CoreType& Machine)
	{
		return false;
	}

	template <typename CoreType> requires HasTwoKeypads<CoreType>
	inline bool get_wait_for_key_release(const CoreType& Machine, uint8_t keypad)
	{
		return Machine.wait_for_key_release(keypad);
	}

	template <typename CoreType>
	inline bool get_wait_for_key_release(const CoreType& Machine, uint8_t keypad)
	{
		return false;
	}

	template <typename CoreType> requires HasSingleVoiceSustainLevel<CoreType>
	inline void set_sustain_level(CoreType& Machine, uint8_t value)
	{
		Machine.sustain_level(value);
	}

	template <typename CoreType> requires HasPlane<CoreType>
	inline void set_plane(CoreType& Machine, uint8_t plane)
	{
		Machine.plane(plane);
	}

	template <typename CoreType> requires HasStackAccess<CoreType> && HasRAMAccess<CoreType> && HasRegisterAccess<CoreType> && HasAddressRegisterAccess<CoreType>
	&& HasInstructionsPerSecondAccumulator<CoreType> && HasInstructionsPerSecond<CoreType> && HasInstructionsLeftInFrame<CoreType> && HasProgramCounter<CoreType>
	&& HasDelayTimer<CoreType> && HasDraw<CoreType> && HasRun<CoreType> && HasInitializeVideo<CoreType> && HasRandom<CoreType> && HasDisplayInterrupt<CoreType> && HasRun<CoreType>
	void machine_execution_tick(CoreType& Machine, std::array<AudioStream, VoiceCount>& VoiceAudioStreams, float main_volume, uint64_t advance_time)
	{
		uint64_t ips_accumulator = Machine.ips_accumulator();
		ips_accumulator += advance_time;
		uint64_t InstructionTick = std::chrono::nanoseconds(1000000000).count() / Machine.instructions_per_second();
		if (ips_accumulator >= InstructionTick)
		{
			uint64_t instruction_count = ips_accumulator / InstructionTick;
			uint32_t instructions_left_in_frame = Machine.instructions_left_in_frame();
			ips_accumulator -= instruction_count * InstructionTick;
			MachineAddressType PC = Machine.program_counter();
			bool display_interrupt = Machine.display_interrupt();
			for ( ; instruction_count; --instruction_count)
			{
				uint8_t first_byte_data = Machine.read_byte_from_RAM(PC);
				uint8_t opcode = (first_byte_data >> 4);
				uint16_t operand = ((first_byte_data & 0xF) << 8) | Machine.read_byte_from_RAM(PC + 1);
				PC += 2;
				if constexpr (UseAddressFlag)
				{
					if (PC > AddressFlag)
					{
						PC &= AddressFlag;
					}
				}
				switch (opcode)
				{
					case 0x0:
					{
						switch (operand)
						{
							case 0xE0:
							{
								Machine.initialize_video();
								break;
							}
							case 0xEE:
							{
								PC = Machine.pop_value_from_stack();
								break;
							}
							case 0xF0:
							{
								if constexpr (MachineCoreFeature.ADSR_Support)
								{
									set_sustain(Machine, false);
								}
								else
								{
									Machine.run(false);
								}
								break;
							}
							case 0xF1:
							{
								if constexpr (MachineCoreFeature.ADSR_Support)
								{
									set_sustain(Machine, true);
								}
								else
								{
									Machine.run(false);
								}
								break;
							}
							default:
							{
								Machine.run(false);
								break;
							}
						}
						break;
					}
					case 0x1:
					{
						PC = operand;
						break;
					}
					case 0x2:
					{
						Machine.push_value_to_stack(PC);
						PC = operand;
						break;
					}
					case 0x3:
					{
						uint8_t x = ((operand & 0xF00) >> 8);
						uint8_t value = (operand & 0xFF);
						if (Machine.read_from_register(x) == value)
						{
							PC += 2;
							if constexpr (UseAddressFlag)
							{
								if (PC > AddressFlag)
								{
									PC &= AddressFlag;
								}
							}
						}
						break;
					}
					case 0x4:
					{
						uint8_t x = ((operand & 0xF00) >> 8);
						uint8_t value = (operand & 0xFF);
						if (Machine.read_from_register(x) != value)
						{
							PC += 2;
							if constexpr (UseAddressFlag)
							{
								if (PC > AddressFlag)
								{
									PC &= AddressFlag;
								}
							}
						}
						break;
					}
					case 0x5:
					{
						uint8_t x = ((operand & 0xF00) >> 8);
						uint8_t y = ((operand & 0xF0) >> 4);
						uint8_t z = (operand & 0xF);
						if (z != 0)
						{
							Machine.run(false);
							break;
						}
						if (Machine.read_from_register(x) == Machine.read_from_register(y))
						{
							PC += 2;
							if constexpr (UseAddressFlag)
							{
								if (PC > AddressFlag)
								{
									PC &= AddressFlag;
								}
							}
						}
						break;
					}
					case 0x6:
					{
						uint8_t x = ((operand & 0xF00) >> 8);
						uint8_t value = (operand & 0xFF);
						Machine.write_to_register(x, value);
						break;
					}
					case 0x7:
					{
						uint8_t x = ((operand & 0xF00) >> 8);
						uint8_t value = Machine.read_from_register(x) + (operand & 0xFF);
						Machine.write_to_register(x, value);
						break;
					}
					case 0x8:
					{
						uint8_t x = ((operand & 0xF00) >> 8);
						uint8_t y = ((operand & 0xF0) >> 4);
						uint8_t z = (operand & 0xF);
						switch (z)
						{
							case 0x0:
							{
								Machine.write_to_register(x, Machine.read_from_register(y));
								break;
							}
							case 0x1:
							{
								uint8_t value = Machine.read_from_register(x) | Machine.read_from_register(y);
								Machine.write_to_register(x, value);
								if constexpr (MachineCoreModifier.VIP_VF_Reset)
								{
									Machine.write_to_register(0xF, 0x00);
								}
								break;
							}
							case 0x2:
							{
								uint8_t value = Machine.read_from_register(x) & Machine.read_from_register(y);
								Machine.write_to_register(x, value);
								if constexpr (MachineCoreModifier.VIP_VF_Reset)
								{
									Machine.write_to_register(0xF, 0x00);
								}
								break;
							}
							case 0x3:
							{
								uint8_t value = Machine.read_from_register(x) ^ Machine.read_from_register(y);
								Machine.write_to_register(x, value);
								if constexpr (MachineCoreModifier.VIP_VF_Reset)
								{
									Machine.write_to_register(0xF, 0x00);
								}
								break;
							}
							case 0x4:
							{
								uint8_t tmp = Machine.read_from_register(x) + Machine.read_from_register(y);
								bool overflow = (tmp < Machine.read_from_register(x));
								Machine.write_to_register(x, tmp);
								Machine.write_to_register(0xF, overflow ? 0x01 : 0x00);
								break;
							}
							case 0x5:
							{
								uint8_t tmp = Machine.read_from_register(x) - Machine.read_from_register(y);
								bool underflow = (tmp > Machine.read_from_register(x));
								Machine.write_to_register(x, tmp);
								Machine.write_to_register(0xF, underflow ? 0x00 : 0x01);
								break;
							}
							case 0x6:
							{
								uint8_t value = 0;
								if constexpr (!MachineCoreModifier.CHIP48_Shift)
								{
									value = Machine.read_from_register(y);
								}
								else
								{
									value = Machine.read_from_register(x);
								}
								uint8_t tmp = value & 0x01;
								Machine.write_to_register(x, value >> 1);
								Machine.write_to_register(0xF, tmp);
								break;
							}
							case 0x7:
							{
								uint8_t tmp = Machine.read_from_register(y) - Machine.read_from_register(x);
								bool underflow = (tmp > Machine.read_from_register(y));
								Machine.write_to_register(x, tmp);
								Machine.write_to_register(0xF, underflow ? 0x00 : 0x01);
								break;
							}
							case 0xE:
							{
								uint8_t value = 0;
								if constexpr (!MachineCoreModifier.CHIP48_Shift)
								{
									value = Machine.read_from_register(y);
								}
								else
								{
									value = Machine.read_from_register(x);
								}
								uint8_t tmp = ((value & 0x80) >> 7);
								Machine.write_to_register(x, value << 1);
								Machine.write_to_register(0xF, tmp);
								break;
							}
							default:
							{
								Machine.run(false);
								break;
							}
						}
						break;
					}
					case 0x9:
					{
						uint8_t x = ((operand & 0xF00) >> 8);
						uint8_t y = ((operand & 0xF0) >> 4);
						uint8_t z = (operand & 0xF);
						if (z != 0)
						{
							Machine.run(false);
							break;
						}
						if (Machine.read_from_register(x) != Machine.read_from_register(y))
						{
							PC += 2;
							if constexpr (UseAddressFlag)
							{
								if (PC > AddressFlag)
								{
									PC &= AddressFlag;
								}
							}
						}
						break;
					}
					case 0xA:
					{
						Machine.write_to_address_register(operand);
						break;
					}
					case 0xB:
					{
						PC = operand + Machine.read_from_register(0);
						if constexpr (UseAddressFlag)
						{
							if (PC > AddressFlag)
							{
								PC &= AddressFlag;
							}
						}
						break;
					}
					case 0xC:
					{
						uint8_t x = ((operand & 0xF00) >> 8);
						uint8_t mask = (operand & 0xFF);
						Machine.write_to_register(x, Machine.random() & mask);
						break;
					}
					case 0xD:
					{
						if constexpr (MachineCoreModifier.VIP_Display_Interrupt)
						{
							if (!display_interrupt)
							{
								PC -= 2;
								break;
							}
						}
						uint8_t x = (Machine.read_from_register((operand & 0xF00) >> 8) & (DisplayResolution.width - 1));
						uint8_t y = (Machine.read_from_register((operand & 0xF0) >> 4) & (DisplayResolution.height - 1));
						uint8_t bytes = (operand & 0xF);
						bool pixels_changed_to_unset = false;
						MachineAddressType I = Machine.read_from_address_register();
						for (uint32_t py = 0; py < bytes; ++py)
						{
							if constexpr (MachineCoreModifier.VIP_Clipping)
							{
								if (y + py >= DisplayResolution.height)
								{
									break;
								}
							}
							uint8_t sprite_data = Machine.read_byte_from_RAM(I + py);
							uint8_t b_offset = 0;
							for (uint32_t px = 0; px < 8; ++px)
							{
								if constexpr (MachineCoreModifier.VIP_Clipping)
								{
									if (x + px >= DisplayResolution.width)
									{
										break;
									}
								}
								uint8_t pixel = ((sprite_data & (0x80 >> b_offset++)) >> (7 - px));
								size_t display_addr = (((y + py) % DisplayResolution.height) * DisplayResolution.width) + ((x + px) % DisplayResolution.width);
								if (Machine.draw_pixel(display_addr, pixel) && !pixels_changed_to_unset)
								{
									pixels_changed_to_unset = true;
								}
							}
						}
						Machine.write_to_register(0xF, pixels_changed_to_unset ? 0x01 : 0x00);
						if constexpr (MachineCoreModifier.VIP_Display_Interrupt)
						{
							display_interrupt = false;
						}
						break;
					}
					case 0xE:
					{
						uint8_t x = ((operand & 0xF00) >> 8);
						uint8_t opcode2 = (operand & 0xFF);
						switch (opcode2)
						{
							case 0x9E:
							{
								uint8_t key_status = 0;
								if constexpr (KeypadCount == 1)
								{
									key_status = get_key_status(Machine, Machine.read_from_register(x) & 0xF);
								}
								else
								{
									key_status = get_key_status(Machine, 0x0, Machine.read_from_register(x) & 0xF);
								}
								if (key_status == 1)
								{
									PC += 2;
									if constexpr (UseAddressFlag)
									{
										if (PC > AddressFlag)
										{
											PC &= AddressFlag;
										}
									}
								}
								break;
							}
							case 0xA1:
							{
								uint8_t key_status = 0;
								if constexpr (KeypadCount == 1)
								{
									key_status = get_key_status(Machine, Machine.read_from_register(x) & 0xF);
								}
								else
								{
									key_status = get_key_status(Machine, 0x0, Machine.read_from_register(x) & 0xF);
								}
								if (key_status == 0)
								{
									PC += 2;
									if constexpr (UseAddressFlag)
									{
										if (PC > AddressFlag)
										{
											PC &= AddressFlag;
										}
									}
								}
								break;
							}
							default:
							{
								Machine.run(false);
								break;
							}
						}
						break;
					}
					case 0xF:
					{
						uint8_t x = ((operand & 0xF00) >> 8);
						uint8_t opcode2 = (operand & 0xFF);
						switch (opcode2)
						{
							case 0x01:
							{
								if constexpr (MachineCoreFeature.Plane_Support)
								{
									set_plane(Machine, x);
								}
								else
								{
									Machine.run(false);
								}
								break;
							}
							case 0x07:
							{
								Machine.write_to_register(x, Machine.delay_timer());
								break;
							}
							case 0x0A:
							{
								bool wait_for_key_release = false;
								if constexpr (KeypadCount == 1)
								{
									wait_for_key_release = get_wait_for_key_release(Machine);
								}
								else
								{
									wait_for_key_release = get_wait_for_key_release(Machine, 0x0);
								}
								if (!wait_for_key_release)
								{
									PC -= 2;
									if constexpr (UseAddressFlag)
									{
										if (PC > AddressFlag)
										{
											PC &= AddressFlag;
										}
									}
									for (uint8_t i = 0x00; i < 0x10; ++i)
									{
										uint8_t key_status = 0;
										if constexpr (KeypadCount == 1)
										{
											key_status = get_key_status(Machine, i);
										}
										else
										{
											key_status = get_key_status(Machine, 0x0, i);
										}
										if (key_status == 1)
										{
											set_wait_for_key_release(Machine, true);
											if constexpr (KeypadCount == 1)
											{
												set_key_pressed(Machine, i);
											}
											else
											{
												set_key_pressed(Machine, 0x0, i);
											}
											break;
										}
									}
								}
								else
								{
									uint8_t key_pressed = 0;
									uint8_t key_status = 0;
									if constexpr (KeypadCount == 1)
									{
										key_pressed = get_key_pressed(Machine);
										key_status = get_key_status(Machine, key_pressed);
									}
									else
									{
										key_pressed = get_key_pressed(Machine, 0x0);
										key_status = get_key_status(Machine, 0x0, key_pressed);
									}
									if (key_status == 0)
									{
										if constexpr (KeypadCount == 1)
										{
											set_wait_for_key_release(Machine, false);
										}
										else
										{
											set_wait_for_key_release(Machine, 0x0, false);
										}
										Machine.write_to_register(x, key_pressed);
									}
									else
									{
										PC -= 2;
										if constexpr (UseAddressFlag)
										{
											if (PC > AddressFlag)
											{
												PC &= AddressFlag;
											}
										}
									}
								}
								break;
							}
							case 0x15:
							{
								Machine.delay_timer(Machine.read_from_register(x));
								break;
							}
							case 0x18:
							{
								uint8_t timer = Machine.read_from_register(x);
								if constexpr (VoiceCount < 2)
								{
									set_sound_timer(Machine, timer);
								}
								else
								{
									set_sound_timer(Machine, 0, timer);
								}
								constexpr size_t frame_sample_count = GetSamplesFromTargetFPS(192000, RefreshRate);
								FloatStereoAudioFrame<frame_sample_count> CurrentFrame;
								constexpr size_t buffer_max = CurrentFrame.size() * sizeof(FloatStereoAudioSample) * 2;
								size_t samples = (frame_sample_count / (Machine.instructions_per_second() / RefreshRate)) * instructions_left_in_frame;
								if constexpr (CoreSoundGeneratorModel == SoundGeneratorModel::Tone)
								{
									ToneGenerator<192000>& sound_generator = get_sound_generator<CoreType, 192000>(Machine);
									sound_generator.adsr_state(ADSR_State::Attack);
									sound_generator.attack(CurrentFrame.size());
									sound_generator.release_ticks(timer);
									generate_frame<ToneGenerator<192000>, FloatStereoAudioFrame<frame_sample_count>, SoundGeneratorModel::Tone>(sound_generator, CurrentFrame, samples, main_volume);
								}
								if (SDL_GetAudioStreamQueued(VoiceAudioStreams[0].get()) <= buffer_max)
								{
									SDL_PutAudioStreamData(VoiceAudioStreams[0].get(), CurrentFrame.data(), samples * sizeof(FloatStereoAudioSample));
								}
								break;
							}
							case 0x19:
							{
								if constexpr (MachineCoreFeature.ADSR_Support)
								{
									uint8_t timer = Machine.read_from_register(x);
									if constexpr (VoiceCount < 2)
									{
										set_attack_timer(Machine, timer);
									}
									constexpr size_t frame_sample_count = GetSamplesFromTargetFPS(192000, RefreshRate);
									if constexpr (CoreSoundGeneratorModel == SoundGeneratorModel::Tone)
									{
										ToneGenerator<192000>& sound_generator = get_sound_generator<CoreType, 192000>(Machine);
										sound_generator.attack_ticks(timer);
										sound_generator.attack(frame_sample_count);
									}
								}
								else
								{
									Machine.run(false);
								}
								break;
							}
							case 0x1A:
							{
								if constexpr (MachineCoreFeature.ADSR_Support)
								{
									uint8_t timer = Machine.read_from_register(x);
									if constexpr (VoiceCount < 2)
									{
										set_decay_timer(Machine, timer);
									}
									constexpr size_t frame_sample_count = GetSamplesFromTargetFPS(192000, RefreshRate);
									if constexpr (CoreSoundGeneratorModel == SoundGeneratorModel::Tone)
									{
										ToneGenerator<192000>& sound_generator = get_sound_generator<CoreType, 192000>(Machine);
										sound_generator.decay_ticks(timer);
										sound_generator.decay(frame_sample_count);
									}
								}
								else
								{
									Machine.run(false);
								}
								break;
							}
							case 0x1B:
							{
								if constexpr (MachineCoreFeature.ADSR_Support)
								{
									uint8_t sustain_level = Machine.read_from_register(x);
									if constexpr (VoiceCount < 2)
									{
										set_sustain_level(Machine, sustain_level);
									}
									constexpr size_t frame_sample_count = GetSamplesFromTargetFPS(192000, RefreshRate);
									if constexpr (CoreSoundGeneratorModel == SoundGeneratorModel::Tone)
									{
										ToneGenerator<192000>& sound_generator = get_sound_generator<CoreType, 192000>(Machine);
										sound_generator.sustain_level(static_cast<float>(sustain_level) / 255.0f);
										switch (sound_generator.adsr_state())
										{
											case ADSR_State::Attack:
											{
												uint8_t attack_timer = 0;
												if constexpr (VoiceCount < 2)
												{
													attack_timer = get_attack_timer(Machine);
												}
												sound_generator.attack_ticks(attack_timer);
												sound_generator.attack(frame_sample_count);
												break;
											}
											case ADSR_State::Decay:
											{
												uint8_t decay_timer = 0;
												if constexpr (VoiceCount < 2)
												{
													decay_timer = get_decay_timer(Machine);
												}
												sound_generator.decay_ticks(decay_timer);
												sound_generator.decay(frame_sample_count);
												break;
											}
										}
									}
								}
								else
								{
									Machine.run(false);
								}
								break;
							}
							case 0x1E:
							{
								MachineAddressType I = Machine.read_from_address_register();
								I += Machine.read_from_register(x);
								Machine.write_to_address_register(I);
								break;
							}
							case 0x29:
							{
								Machine.write_to_address_register(LoResFontAddressTable[Machine.read_from_register(x) & 0xF]);
								break;
							}
							case 0x33:
							{
								MachineAddressType current_address = Machine.read_from_address_register();
								uint8_t tmp = Machine.read_from_register(x);
								std::array<uint8_t, 3> digit;
								for (size_t i = 0; i < digit.size(); ++i)
								{
									digit[i] = tmp % 10;
									tmp /= 10;
								}
								for (size_t i = 0; i < digit.size(); ++i)
								{
									Machine.write_byte_to_RAM(current_address, digit[2 - i]);
									++current_address;
									if constexpr (UseAddressFlag)
									{
										current_address &= AddressFlag;
									}
								}
								break;
							}
							case 0x55:
							{
								MachineAddressType I = Machine.read_from_address_register();
								for (uint8_t i = 0; i <= x; ++i)
								{
									MachineAddressType current_address = I + i;
									if constexpr (UseAddressFlag)
									{
										current_address &= AddressFlag;
									}
									Machine.write_byte_to_RAM(current_address, Machine.read_from_register(i));
								}
								I += x;
								if constexpr (!MachineCoreModifier.CHIP48_LoadStore)
								{
									++I;
								}
								Machine.write_to_address_register(I);
								break;
							}
							case 0x65:
							{
								MachineAddressType I = Machine.read_from_address_register();
								for (uint8_t i = 0; i <= x; ++i)
								{
									MachineAddressType current_address = I + i;
									if constexpr (UseAddressFlag)
									{
										current_address &= AddressFlag;
									}
									Machine.write_to_register(i, Machine.read_byte_from_RAM(current_address));
								}
								I += x;
								if constexpr (!MachineCoreModifier.CHIP48_LoadStore)
								{
									++I;
								}
								Machine.write_to_address_register(I);
								break;
							}
							default:
							{
								Machine.run(false);
								break;
							}
						}
						break;
					}
				}
				if (!Machine.run())
				{
					return;
				}
				--instructions_left_in_frame;
				if (!instructions_left_in_frame)
				{
					instructions_left_in_frame = Machine.instructions_per_second() / RefreshRate;
					if constexpr (MachineCoreModifier.VIP_Display_Interrupt)
					{
						display_interrupt = true;
					}
					delay_timer_tick(Machine);
					sound_timer_tick(Machine, VoiceAudioStreams, main_volume);
				}
			}
			Machine.instructions_left_in_frame(instructions_left_in_frame);
			Machine.program_counter(PC);
			Machine.display_interrupt(display_interrupt);
		}
		Machine.ips_accumulator(ips_accumulator);
	}
}