#pragma once
#include "core_base.hpp"
#include "cores/chip8.hpp"
#include "chip8_fonts/vip.hpp"

namespace StarCHIP8
{
	using MachineCore = StarCHIP8::CHIP8::Core<StarCHIP8::Fonts::VIP::LoResFonts, StarCHIP8::Fonts::VIP::HiResFonts>;

	inline constexpr Resolution DisplayResolution = StarCHIP8::CHIP8::DisplayResolution;
	inline constexpr uint16_t RefreshRate = StarCHIP8::CHIP8::RefreshRate;

	using ROMData = StarCHIP8::CHIP8::ROMData;
}
