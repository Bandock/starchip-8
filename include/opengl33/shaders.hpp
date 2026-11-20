#pragma once
#include "opengl_base.hpp"

namespace StarCHIP8
{
	namespace OpenGL
	{
		namespace OpenGL33
		{
			namespace Shader
			{
				constexpr ShaderInfo PrimaryVertexShader = {
					"Primary Vertex Shader",
					R"(#version 330

layout(location = 0) in vec2 pos;
layout(location = 1) in vec2 tex;

out vec2 outTex;

void main()
{
	gl_Position = vec4(pos, 0.0f, 1.0f);
	outTex = tex;
})",
					GL_VERTEX_SHADER
				};

				constexpr ShaderInfo SecondaryFramebufferFragmentShader = {
					"Secondary Framebuffer Fragment Shader",
					R"(#version 330

in vec2 outTex;

out vec4 outColor;

uniform sampler2D SecondaryFramebufferTexture;

void main()
{
	ivec2 texDim = textureSize(SecondaryFramebufferTexture, 0);
	outColor = texelFetch(SecondaryFramebufferTexture, ivec2(int(outTex.x * float(texDim.x)), int(outTex.y * float(texDim.y))), 0);
})",
					GL_FRAGMENT_SHADER
				};

				constexpr ShaderInfo FontFragmentShader = { 
					"Font Fragment Shader",
					R"(#version 330

layout(std140) uniform FontControl
{
	vec4 FontColor;
	uint FontFlags;
};

in vec2 outTex;

layout(location = 0) out vec4 outColor;

uniform usampler2D CurrentTexture;

void main()
{
	ivec2 texDim = textureSize(CurrentTexture, 0);
	uvec4 color_data = texelFetch(CurrentTexture, ivec2(int(outTex.x * float(texDim.x)), int(outTex.y * float(texDim.y))), 0);
	outColor = (color_data.r == ((FontFlags & 0x01u) == 0x01u ? 0u : 1u)) ? FontColor : vec4(0.0f, 0.0f, 0.0f, 1.0f);
})",
					GL_FRAGMENT_SHADER
				};

				constexpr ShaderInfo MachineFragmentShader = {
					"Machine Fragment Shader",
					R"(#version 330

in vec2 outTex;

layout(location = 0) out vec4 outColor;

uniform usampler2D DisplayTexture;

void main()
{
	ivec2 texDim = textureSize(DisplayTexture, 0);
	uvec4 color_data = texelFetch(DisplayTexture, ivec2(int(outTex.x * float(texDim.x)), int(outTex.y * float(texDim.y))), 0);
	outColor = vec4(float(color_data.r) / 255.0f, float(color_data.g) / 255.0f, float(color_data.b) / 255.0f, float(color_data.a) / 255.0f);
})",
					GL_FRAGMENT_SHADER
				};
			}
		}
	}
}