#pragma once
#include <array>
#include <memory>
#include <variant>
#include "renderer_type.hpp"
#include "opengl33/renderer.hpp"
#include "opengl21/renderer.hpp"

namespace StarCHIP8
{
	constexpr struct
	{
		bool OpenGL21 = true;
		bool OpenGL33 = true;
		bool OpenGLES2 = false;
		bool OpenGLES3 = false;
	} RendererSupport;

	constexpr std::array<RendererType, 2> SupportedRendererTypes = { RendererType::OpenGL_33, RendererType::OpenGL_21 };
	using RendererVariant = std::variant<std::unique_ptr<StarCHIP8::OpenGL::OpenGL33::Renderer>, std::unique_ptr<StarCHIP8::OpenGL::OpenGL21::Renderer>>;
}
