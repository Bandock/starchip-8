#pragma once

#include <array>

namespace StarCHIP8
{
	enum class RendererType
	{
		OpenGL_21,
		OpenGL_33,
		OpenGLES_2,
		OpenGLES_3
	};

	/*
	template <RendererType Type, RendererType... Args>
	consteval bool CheckCompatibleRendererType()
	{
		std::array<RendererType, sizeof...(Args)> CompatibleTypes = { Args... };
		for (size_t i = 0; i < CompatibleTypes.size(); ++i)
		{
			if (Type == CompatibleTypes[i])
			{
				return true;
			}
		}
		return false;
	}
	*/
}