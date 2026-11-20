#pragma once
#include <cstdint>
#include <array>
#include "renderer_base.hpp"
#include "../current_core.hpp"

namespace StarCHIP8
{
	namespace OpenGL
	{
		namespace OpenGL21
		{
			class Renderer
			{
				public:
					Renderer();
					Renderer(Renderer& SrcRenderer);
					Renderer(Renderer&& SrcRenderer);
					~Renderer();

					Renderer operator=(Renderer SrcRenderer);
				private:
					std::array<uint8_t, DisplayResolution.width* DisplayResolution.height> display_buffer;
			};
		}
	}
}