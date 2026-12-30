#pragma once
#include <cstdint>
#include <array>
#include <algorithm>
#include <memory>
#include <concepts>
#include <SDL3/SDL.h>
#include <fmt/core.h>

namespace StarCHIP8
{
	struct AudioStreamDeleter
	{
		void operator()(SDL_AudioStream* stream)
		{
			SDL_DestroyAudioStream(stream);
			fmt::print("Audio Stream successfully destroyed.\n");
		}
	};

	using AudioStream = std::unique_ptr<SDL_AudioStream, AudioStreamDeleter>;

	template <typename T>
	struct StereoAudioSample
	{
		T left;
		T right;
	};

	using FloatStereoAudioSample = StereoAudioSample<float>;

	template <typename T, size_t samples>
	using AudioFrame = std::array<T, samples>;

	template <size_t samples>
	using FloatStereoAudioFrame = AudioFrame<FloatStereoAudioSample, samples>;

	template <typename T>
	concept HasSize = requires(T obj)
	{
		{ obj.size() } -> std::convertible_to<size_t>;
	};

	template <typename T>
	concept FrameHasStereoAudio = requires(T obj)
	{
		{ obj[0].left } -> std::convertible_to<float>;
		{ obj[0].right } -> std::convertible_to<float>;
	};

	consteval size_t GetSamplesFromTargetFPS(uint32_t sample_rate, uint16_t fps)
	{
		return sample_rate / fps;
	}

	enum class SoundGeneratorModel
	{
		Tone, Sample
	};

	enum class ADSR_State
	{
		Attack, Decay, Sustain, Release, Off
	};

	template <typename T>
	concept HasSampleRate = requires(T obj)
	{
		{ obj.sample_rate() } -> std::convertible_to<uint32_t>;
	};

	template <typename T>
	concept HasFrequency = requires(T obj)
	{
		{ obj.frequency(220.0f) };
		{ obj.frequency() } -> std::convertible_to<float>;
	};

	template <typename T>
	concept HasVolume = requires(T obj)
	{
		{ obj.volume(1.0f) };
		{ obj.volume() } -> std::convertible_to<float>;
	};

	template <typename T>
	concept HasSustainLevel = requires(T obj)
	{
		{ obj.sustain_level(1.0f) };
		{ obj.sustain_level() } -> std::convertible_to<float>;
	};

	template <typename T>

	concept HasPhase = requires(T obj)
	{
		{ obj.phase(0.0f) };
		{ obj.phase() } -> std::convertible_to<float>;
	};

	template <typename T>
	concept HasAttack = requires(T obj)
	{
		{ obj.attack(192000u / 60u) };
		{ obj.attack_rate() } -> std::convertible_to<float>;
		{ obj.attack_ticks(0u) };
		{ obj.attack_ticks() } -> std::convertible_to<uint8_t>;
	};

	template <typename T>
	concept HasDecay = requires(T obj)
	{
		{ obj.decay(192000u / 60u) };
		{ obj.decay_rate() } -> std::convertible_to<float>;
		{ obj.decay_ticks(0u) };
		{ obj.decay_ticks() } -> std::convertible_to<uint8_t>;
	};

	template <typename T>
	concept HasRelease = requires(T obj)
	{
		{ obj.release(192000u / 60u) };
		{ obj.release_rate() } -> std::convertible_to<float>;
		{ obj.release_ticks(0u) };
		{ obj.release_ticks() } -> std::convertible_to<uint8_t>;
	};

	template <typename T>
	concept HasADSRState = requires(T obj)
	{
		{ obj.adsr_state(ADSR_State::Attack) };
		{ obj.adsr_state() } -> std::convertible_to<ADSR_State>;
	};

	template <typename T>
	concept HasSustain = requires(T obj)
	{
		{ obj.sustain(true) };
		{ obj.sustain() } -> std::convertible_to<bool>;
	};

	template <typename T>
	concept HasChannel = requires(T obj)
	{
		{ obj.channel(0u) };
		{ obj.channel() } -> std::convertible_to<uint8_t>;
	};
	
	template <uint32_t sample_rate_>
	class ToneGenerator
	{
		public:
			ToneGenerator() : frequency_(220.0f), current_volume_(0.0f), sustain_level_(1.0f), phase_(0.0f), attack_rate_(0.0f), decay_rate_(0.0f), release_rate_(0.0f),
			current_adsr_state_(ADSR_State::Off), sustain_(false), attack_ticks_(0u), decay_ticks_(0u), release_ticks_(0u), channel_(0x03)
			{

			}
			
			~ToneGenerator() = default;

			inline void Reset()
			{
				current_volume_ = 0.0f;
				sustain_level_ = 1.0f;
				phase_ = 0.0f;
				attack_rate_ = 0.0f;
				decay_rate_ = 0.0f;
				release_rate_ = 0.0f;
				current_adsr_state_ = ADSR_State::Off;
				sustain_ = false;
				attack_ticks_ = 0u;
				decay_ticks_ = 0u;
				release_ticks_ = 0u;
				channel_ = 0x03;
			}

			consteval inline uint32_t sample_rate() const
			{
				return sample_rate_;
			}

			constexpr inline void frequency(float freq)
			{
				frequency_ = std::clamp(freq, 0.0f, static_cast<float>(sample_rate) / 2.0f); // Clamped to the Nyquist Frequency
			}

			constexpr inline float frequency() const
			{
				return frequency_;
			}

			constexpr inline void volume(float vol)
			{
				current_volume_ = std::clamp(vol, 0.0f, 1.0f);
			}

			constexpr inline float volume() const
			{
				return current_volume_;
			}

			constexpr inline void sustain_level(float sustain)
			{
				sustain_level_ = std::clamp(sustain, 0.0f, 1.0f);
			}

			constexpr inline float sustain_level() const
			{
				return sustain_level_;
			}

			constexpr inline void phase(float value)
			{
				phase_ = value;
			}

			constexpr inline float phase() const
			{
				return phase_;
			}

			constexpr inline void attack_ticks(uint8_t ticks)
			{
				attack_ticks_ = ticks;
			}

			constexpr inline uint8_t attack_ticks() const
			{
				return attack_ticks_;
			}

			constexpr inline void attack(size_t samples_per_tick)
			{
				attack_rate_ = attack_ticks_ ? ((1.0f / static_cast<float>(attack_ticks_) / static_cast<float>(samples_per_tick)) * (1.0f - current_volume_)) : 0.0f;
			}

			constexpr inline float attack_rate() const
			{
				return attack_rate_;
			}

			constexpr inline void decay_ticks(uint8_t ticks)
			{
				decay_ticks_ = ticks;
			}

			constexpr inline uint8_t decay_ticks() const
			{
				return decay_ticks_;
			}

			constexpr inline void decay(uint8_t samples_per_tick)
			{
				decay_rate_ = decay_ticks_ ? ((1.0f / static_cast<float>(decay_ticks_) / static_cast<float>(samples_per_tick)) * std::clamp(current_volume_ - sustain_level_, sustain_level_, 1.0f)) : 0.0f;
			}

			constexpr inline float decay_rate() const
			{
				return decay_rate_;
			}

			constexpr inline void release_ticks(uint8_t ticks)
			{
				release_ticks_ = ticks;
			}

			constexpr inline uint8_t release_ticks() const
			{
				return release_ticks_;
			}

			constexpr inline void release(size_t samples_per_tick)
			{
				release_rate_ = release_ticks_ ? ((1.0f / static_cast<float>(release_ticks_) / static_cast<float>(samples_per_tick)) * sustain_level_) : 0.0f;
			}

			constexpr inline float release_rate() const
			{
				return release_rate_;
			}

			constexpr inline void adsr_state(ADSR_State state)
			{
				current_adsr_state_ = state;
			}

			constexpr ADSR_State adsr_state() const
			{
				return current_adsr_state_;
			}

			constexpr inline void sustain(bool sustain_mode)
			{
				sustain_ = sustain_mode;
			}

			constexpr inline bool sustain() const
			{
				return sustain_;
			}

			constexpr inline void channel(uint8_t mask)
			{
				channel_ = mask;
			}

			constexpr inline uint8_t channel() const
			{
				return channel_;
			}
		private:
			float frequency_;
			float current_volume_;
			float sustain_level_;
			float phase_;
			float attack_rate_;
			float decay_rate_;
			float release_rate_;
			ADSR_State current_adsr_state_;
			bool sustain_;
			uint8_t attack_ticks_;
			uint8_t decay_ticks_;
			uint8_t release_ticks_;
			uint8_t channel_;
	};

	template <typename SoundGeneratorType> requires HasFrequency<SoundGeneratorType>
	inline void set_frequency(SoundGeneratorType& generator, float freq)
	{
		generator.frequency(freq);
	}

	template <typename SoundGeneratorType>
	inline void set_frequency(SoundGeneratorType& generator, float freq)
	{

	}

	template <typename SoundGeneratorType> requires HasFrequency<SoundGeneratorType>
	inline float get_frequency(SoundGeneratorType& generator)
	{
		return generator.frequency();
	}

	template <typename SoundGeneratorType>
	inline float get_frequency(SoundGeneratorType& generator)
	{
		return 0.0f;
	}

	template <typename SoundGeneratorType> requires HasPhase<SoundGeneratorType>
	inline void set_phase(SoundGeneratorType& generator, float phase)
	{
		generator.phase(phase);
	}

	template <typename SoundGeneratorType>
	inline void set_phase(SoundGeneratorType& generator, float phase)
	{

	}

	template <typename SoundGeneratorType> requires HasPhase<SoundGeneratorType>
	inline float get_phase(SoundGeneratorType& generator)
	{
		return generator.phase();
	}

	template <typename SoundGeneratorType>
	inline float get_phase(SoundGeneratorType& generator)
	{
		return 0.0f;
	}

	template <typename SoundGeneratorType, typename FrameType, SoundGeneratorModel sound_generator_model> requires HasSampleRate<SoundGeneratorType> && HasVolume<SoundGeneratorType>
	&& HasSustainLevel<SoundGeneratorType> && HasAttack<SoundGeneratorType> && HasDecay<SoundGeneratorType> && HasRelease<SoundGeneratorType> && HasADSRState<SoundGeneratorType>
	&& HasSustain<SoundGeneratorType> && HasChannel<SoundGeneratorType> && HasSize<FrameType> && FrameHasStereoAudio<FrameType>
	void generate_frame(SoundGeneratorType& generator, FrameType& frame, size_t samples, float main_volume)
	{
		constexpr uint32_t sample_rate = generator.sample_rate();
		constexpr float sample_rate_f = static_cast<float>(sample_rate);
		constexpr float phase_rate = 1.0f / sample_rate_f;
		float current_volume = generator.volume();
		float sustain_level = generator.sustain_level();
		float phase = get_phase(generator);
		float attack_rate = generator.attack_rate();
		float decay_rate = generator.decay_rate();
		float release_rate = generator.release_rate();
		ADSR_State current_adsr_state = generator.adsr_state();
		bool sustain = generator.sustain();
		uint8_t channel = generator.channel();
		if (samples == 0)
		{
			samples = frame.size();
		}
		else
		{
			samples = std::clamp(samples, static_cast<size_t>(1), frame.size());
		}
		if constexpr (sound_generator_model == SoundGeneratorModel::Tone);
		{
			float frequency = get_frequency(generator);
			for (size_t i = 0; i < samples; ++i)
			{
				float value = 0.0f;
				if (frequency > 0.0f)
				{
					value = (phase < (0.5f / frequency)) ? 1.0f : -1.0f;
				}
				else
				{
					value = 1.0f;
				}
				if (channel & 0x01)
				{
					frame[i].left = value;
				}
				if (channel & 0x02)
				{
					frame[i].right = value;
				}
				phase += phase_rate;
				if (phase > (1.0f / frequency))
				{
					phase -= (1.0f / frequency);
				}
			}
			set_phase(generator, phase);
		}
		for (size_t i = 0; i < frame.size(); ++i)
		{
			if (channel & 0x01)
			{
				frame[i].left *= current_volume * main_volume;
			}
			if (channel & 0x02)
			{
				frame[i].right *= current_volume * main_volume;
			}
			switch (current_adsr_state)
			{
				case ADSR_State::Attack:
				{
					if (attack_rate > 0.0f)
					{
						current_volume = std::clamp(current_volume + attack_rate, 0.0f, 1.0f);
						if (current_volume == 1.0f)
						{
							current_adsr_state = ADSR_State::Decay;
							generator.decay(frame.size());
							decay_rate = generator.decay_rate();
						}
						break;
					}
					else
					{
						current_volume = 1.0f;
						current_adsr_state = ADSR_State::Decay;
						generator.decay(frame.size());
						decay_rate = generator.decay_rate();
					}
				}
				case ADSR_State::Decay:
				{
					if (decay_rate > 0.0f)
					{
						current_volume = std::clamp(current_volume - decay_rate, sustain_level, 1.0f);
						if (current_volume == sustain_level)
						{
							current_adsr_state = ADSR_State::Sustain;
						}
						break;
					}
					else
					{
						current_volume = sustain_level;
						current_adsr_state = ADSR_State::Sustain;
					}
				}
				case ADSR_State::Sustain:
				{
					if (!sustain)
					{
						current_adsr_state = ADSR_State::Release;
						generator.release(frame.size());
						release_rate = generator.release_rate();
					}
					break;
				}
				case ADSR_State::Release:
				{
					current_volume = (release_rate > 0.0f) ? std::clamp(current_volume - release_rate, 0.0f, 1.0f) : 0.0f;
					if (current_volume == 0.0f)
					{
						current_adsr_state = ADSR_State::Off;
					}
					break;
				}
			}
		}
		generator.volume(current_volume);
		generator.adsr_state(current_adsr_state);
	}
}