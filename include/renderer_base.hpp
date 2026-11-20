#pragma once
#include <cstdint>
#include <array>
#include <concepts>

namespace StarCHIP8
{
	enum class DisplayType
	{
		Emulator, Machine
	};

	template <typename T>
	concept HasCurrentDisplayType = requires(T obj)
	{
		{ obj.current_display_type() } -> std::convertible_to<DisplayType>;
	};

	template <typename T>
	struct ColorData
	{
		T r;
		T g;
		T b;
		T a;
	};

	struct Vertex
	{
		std::array<float, 2> pos;
		std::array<float, 2> tex;
	};

	template <typename T>
	concept HasVertices = requires(T obj)
	{
		{ obj.vertices() } -> std::convertible_to<std::array<Vertex, 4>>;
	};

	struct alignas(16) FontControlData
	{
		ColorData<float> FontColor;
		uint32_t FontFlags;
	};

	template <typename T>
	concept HasFontColor = requires(T obj)
	{
		{ obj.font_color() } -> std::convertible_to<ColorData<float>>;
	};

	template <typename T>
	concept HasFontFlags = requires(T obj)
	{
		{ obj.font_flags() } -> std::convertible_to<uint32_t>;
	};

	template <typename RendererType> requires HasCurrentDisplayType<RendererType>
	void SetDisplayType(RendererType& renderer, DisplayType type)
	{
		renderer.current_display_type(type);
	}

	template <typename RendererType> requires HasCurrentDisplayType<RendererType>
	DisplayType GetDisplayType(const RendererType& renderer)
	{
		return renderer.current_display_type();
	}

	template <typename RendererType> requires HasFontColor<RendererType>
	void SetFontColor(RendererType& renderer, uint8_t r, uint8_t g, uint8_t b)
	{
		ColorData<float> color = { r / 255.0f, g / 255.0f, b / 255.0f, 1.0f };
		if (renderer.font_color().r != r || renderer.font_color().g != g || renderer.font_color().b != b)
		{
			renderer.font_color(color.r, color.g, color.b);
		}
	}

	template <typename RendererType> requires HasFontFlags<RendererType>
	void SetFontFlags(RendererType& renderer, uint32_t flags)
	{
		if (renderer.font_flags() != flags)
		{
			renderer.font_flags(flags);
		}
	}
}