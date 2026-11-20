#pragma once
#include <cstdint>
#include <fmt/core.h>
#include <array>
#include <vector>
#include <string>
#include <algorithm>
#include <concepts>
#include "renderer_base.hpp"
#include "current_core.hpp"
#include <GL/glew.h>

namespace StarCHIP8
{
	namespace OpenGL
	{
		struct ShaderInfo
		{
			const char* name;
			const char* code;
			GLuint type;
		};

		constexpr size_t quad_count = 1000;
		constexpr size_t vertex_count = quad_count * 4;
		constexpr size_t indices_count = quad_count * 6;

		consteval std::array<uint16_t, indices_count> SetupQuadIndices()
		{
			std::array<uint16_t, indices_count> indices;
			for (size_t i = 0; i < quad_count; ++i)
			{
				indices[i * 6] = i * 4;
				indices[(i * 6) + 1] = (i * 4) + 2;
				indices[(i * 6) + 2] = (i * 4) + 1;
				indices[(i * 6) + 3] = (i * 4) + 2;
				indices[(i * 6) + 4] = (i * 4) + 3;
				indices[(i * 6) + 5] = (i * 4) + 1;
			}
			return indices;
		}

		constexpr std::array<Vertex, 4> default_vertices = {
			Vertex{ { -1.0f, 1.0f }, { 0.0f, 1.0f } },
			Vertex{ { 1.0f, 1.0f }, { 1.0f, 1.0f } },
			Vertex{ { -1.0f, -1.0f }, { 0.0f, 0.0f } },
			Vertex{ { 1.0f, -1.0f }, { 1.0f, 0.0f } }
		};

		constexpr size_t default_vertices_buffer_size = default_vertices.size() * sizeof(Vertex);

		constexpr std::array<uint16_t, indices_count> indices = SetupQuadIndices();

		constexpr size_t indices_buffer_size = indices.size() * sizeof(GLuint);

		template <typename T>
		concept HasSecondaryFramebufferProgram = requires(T obj)
		{
			{ obj.secondary_framebuffer_program() } -> std::convertible_to<GLuint>;
		};

		template <typename T>
		concept HasFontProgram = requires(T obj)
		{
			{ obj.font_program() } -> std::convertible_to<GLuint>;
		};

		template <typename T>
		concept HasMachineProgram = requires(T obj)
		{
			{ obj.machine_program() } -> std::convertible_to<GLuint>;
		};

		template <typename T>
		concept HasCurrentProgram = requires(T obj)
		{
			{ obj.current_program() } -> std::convertible_to<GLuint>;
		};

		template <typename T>
		concept HasSecondaryFramebufferTexture = requires(T obj)
		{
			{ obj.secondary_framebuffer_texture() } -> std::convertible_to<GLuint>;
		};

		template <typename T>
		concept HasMenuFontTexture = requires(T obj)
		{
			{ obj.menu_font_texture() } -> std::convertible_to<GLuint>;
		};

		template <typename T>
		concept HasDisplayTexture = requires(T obj)
		{
			{ obj.display_texture() } -> std::convertible_to<GLuint>;
		};

		template <typename T>
		concept HasCurrentTexture = requires(T obj)
		{
			{ obj.current_texture() } -> std::convertible_to<GLuint>;
		};

		template <typename T>
		concept HasFontControlUniformBufferObject = requires(T obj)
		{
			{ obj.font_control_uniform_buffer_object() } -> std::convertible_to<GLuint>;
		};

		template <typename T>
		concept HasSecondaryFramebufferObject = requires(T obj)
		{
			{ obj.secondary_framebuffer_object() } -> std::convertible_to<GLuint>;
		};

		template <typename T>
		concept HasCurrentFramebufferObject = requires(T obj)
		{
			{ obj.current_framebuffer_object() } -> std::convertible_to<GLuint>;
		};

		template <typename T>
		concept HasDisplay = requires(T obj)
		{
			{ obj.display() } -> std::convertible_to<std::array<ColorData<uint8_t>, DisplayResolution.width * DisplayResolution.height>>;
		};

		template <typename T>
		concept HasCompiledShaders = requires(T obj)
		{
			{ obj.compiled_shaders() } -> std::convertible_to<std::vector<GLuint>>;
		};

		template <typename T>
		concept HasLinkedPrograms = requires(T obj)
		{
			{ obj.linked_programs() } -> std::convertible_to<std::vector<GLuint>>;
		};

		template <typename T>
		concept HasGeneratedBufferObjects = requires(T obj)
		{
			{ obj.generated_buffer_objects() } -> std::convertible_to<std::vector<GLuint>>;
		};

		template <typename T>
		concept HasGeneratedTextures = requires(T obj)
		{
			{ obj.generated_textures() } -> std::convertible_to<std::vector<GLuint>>;
		};

		inline bool CompileShader(GLuint& shader, const ShaderInfo info)
		{
			int32_t compile_status = 0, info_log_len = 0;
			if (shader != 0)
			{
				glDeleteShader(shader);
			}
			shader = glCreateShader(info.type);
			fmt::print("Compiling {}...\n", info.name);
			glShaderSource(shader, 1, &info.code, nullptr);
			glCompileShader(shader);
			glGetShaderiv(shader, GL_COMPILE_STATUS, &compile_status);
			if (compile_status == GL_FALSE)
			{
				glGetShaderiv(shader, GL_INFO_LOG_LENGTH, &info_log_len);
				std::vector<char> info_log(info_log_len);
				glGetShaderInfoLog(shader, info_log.size(), nullptr, info_log.data());
				glDeleteShader(shader);
				fmt::print("Shader Compilation Failed.\n");
				fmt::print("{}\n", info_log.data());
				return false;
			}
			return true;
		}

		inline bool LinkProgram(const char* name, GLuint& program, std::vector<GLuint> shader_list)
		{
			int32_t link_status = 0, info_log_len = 0;
			if (shader_list.size() == 0)
			{
				return false;
			}
			if (program != 0)
			{
				glDeleteProgram(program);
			}
			program = glCreateProgram();
			for (auto& i : shader_list)
			{
				glAttachShader(program, i);
			}
			fmt::print("Linking {}...\n", name);
			glLinkProgram(program);
			glGetProgramiv(program, GL_LINK_STATUS, &link_status);
			if (link_status == GL_FALSE)
			{
				glGetProgramiv(program, GL_INFO_LOG_LENGTH, &info_log_len);
				std::vector<char> info_log(info_log_len);
				glGetProgramInfoLog(program, info_log.size(), nullptr, info_log.data());
				glDeleteProgram(program);
				fmt::print("Program Link Failed.\n");
				fmt::print("{}\n", info_log.data());
				return false;
			}
			return true;
		}

		template <typename RendererType> requires HasCompiledShaders<RendererType> && HasLinkedPrograms<RendererType> && HasGeneratedBufferObjects<RendererType>
		&& HasGeneratedTextures<RendererType>
		void PerformCleanup(RendererType &renderer)
		{
			for (auto &i : renderer.generated_textures())
			{
				glDeleteTextures(1, &i);
			}
			for (auto &i : renderer.generated_buffer_objects())
			{
				glDeleteBuffers(1, &i);
			}
			for (auto &i : renderer.linked_programs())
			{
				glDeleteProgram(i);
			}
			for (auto &i : renderer.compiled_shaders())
			{
				glDeleteShader(i);
			}
		}

		template <typename RendererType, bool UseDrawFramebufferTarget> requires HasSecondaryFramebufferProgram<RendererType> && HasMachineProgram<RendererType>
		&& HasCurrentProgram<RendererType> && HasSecondaryFramebufferTexture<RendererType> && HasDisplayTexture<RendererType> && HasCurrentTexture<RendererType>
		&& HasSecondaryFramebufferObject<RendererType> && HasCurrentFramebufferObject<RendererType> && HasCurrentDisplayType<RendererType>
		void Render(RendererType &renderer)
		{
			constexpr GLuint framebuffer_target = (UseDrawFramebufferTarget ? GL_DRAW_FRAMEBUFFER : GL_FRAMEBUFFER);
			if (renderer.current_framebuffer_object() != 0)
			{
				renderer.current_framebuffer_object(0);
				glBindFramebuffer(framebuffer_target, 0);
			}
			switch (renderer.current_display_type())
			{
				case DisplayType::Emulator:
				{
					if (renderer.current_program() != renderer.secondary_framebuffer_program())
					{
						renderer.current_program(renderer.secondary_framebuffer_program());
						glUseProgram(renderer.secondary_framebuffer_program());
					}
					if (renderer.current_texture() != renderer.secondary_framebuffer_texture())
					{
						renderer.current_texture(renderer.secondary_framebuffer_texture());
						glBindTexture(GL_TEXTURE_2D, renderer.secondary_framebuffer_texture());
					}
					break;
				}
				case DisplayType::Machine:
				{
					if (renderer.current_program() != renderer.machine_program())
					{
						renderer.current_program(renderer.machine_program());
						glUseProgram(renderer.machine_program());
					}
					if (renderer.current_texture() != renderer.display_texture())
					{
						renderer.current_texture(renderer.display_texture());
						glBindTexture(GL_TEXTURE_2D, renderer.display_texture());
					}
					break;
				}
			}
			glClear(GL_COLOR_BUFFER_BIT);
			glDrawElements(GL_TRIANGLES, indices.size(), GL_UNSIGNED_SHORT, reinterpret_cast<void *>(0));
		}

		template <typename RendererType, bool UseDrawFramebufferTarget> requires HasSecondaryFramebufferObject<RendererType> && HasCurrentFramebufferObject<RendererType>
		void ClearSecondaryFramebuffer(RendererType &renderer)
		{
			constexpr GLuint framebuffer_target = (UseDrawFramebufferTarget ? GL_DRAW_FRAMEBUFFER : GL_FRAMEBUFFER);
			if (renderer.current_framebuffer_object() != renderer.secondary_framebuffer_object())
			{
				renderer.current_framebuffer_object(renderer.secondary_framebuffer_object());
				glBindFramebuffer(framebuffer_target, renderer.secondary_framebuffer_object());
			}
			glClear(GL_COLOR_BUFFER_BIT);
		}

		template <typename RendererType> requires HasDisplayTexture<RendererType> && HasCurrentTexture<RendererType>
		void ClearDisplay(RendererType &renderer)
		{
			if (renderer.current_texture() != renderer.display_texture())
			{
				renderer.current_texture(renderer.display_texture());
				glBindTexture(GL_TEXTURE_2D, renderer.display_texture());
			}
			std::fill(renderer.display().begin(), renderer.display().end(), ColorData<uint8_t> { 0, 0, 0, 255 });
			glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, DisplayResolution.width, DisplayResolution.height, GL_RGBA, GL_UNSIGNED_BYTE, renderer.display().data());
		}

		template <typename RendererType> requires HasFontColor<RendererType> && HasFontControlUniformBufferObject<RendererType>
		void SetFontColor(RendererType &renderer, uint8_t r, uint8_t g, uint8_t b)
		{
			ColorData <float> color = { r / 255.0f, g / 255.0f, b / 255.0f, 1.0f };
			if (renderer.font_color().r != color.r || renderer.font_color().g != color.g || renderer.font_color().b != color.b)
			{
				renderer.font_color(color.r, color.g, color.b);
				glBindBuffer(GL_UNIFORM_BUFFER, renderer.font_control_uniform_buffer_object());
				glBufferSubData(GL_UNIFORM_BUFFER, 0, sizeof(color), &color);
			}
		}

		template <typename RendererType> requires HasFontFlags<RendererType> && HasFontControlUniformBufferObject<RendererType>
		void SetFontFlags(RendererType &renderer, uint32_t flags)
		{
			if (renderer.font_flags() != flags)
			{
				renderer.font_flags(flags);
				glBindBuffer(GL_UNIFORM_BUFFER, renderer.font_control_uniform_buffer_object());
				constexpr size_t offset = sizeof(ColorData<float>);
				glBufferSubData(GL_UNIFORM_BUFFER, sizeof(ColorData<float>), sizeof(flags), &flags);
			}
		}

		template <typename RendererType, bool UseDrawFramebufferTarget> requires HasFontProgram<RendererType> && HasCurrentProgram<RendererType> && HasMenuFontTexture<RendererType>
		&& HasCurrentTexture<RendererType> && HasSecondaryFramebufferObject<RendererType> && HasCurrentFramebufferObject<RendererType>
		void DrawChar(RendererType &renderer, char character, uint16_t x, uint16_t y)
		{
			constexpr GLuint framebuffer_target = (UseDrawFramebufferTarget ? GL_DRAW_FRAMEBUFFER : GL_FRAMEBUFFER);
			if (renderer.current_texture() != renderer.menu_font_texture())
			{
				renderer.current_texture(renderer.menu_font_texture());
				glBindTexture(GL_TEXTURE_2D, renderer.menu_font_texture());
			}
			if (renderer.current_framebuffer_object() != renderer.secondary_framebuffer_object())
			{
				renderer.current_framebuffer_object(renderer.secondary_framebuffer_object());
				glBindFramebuffer(framebuffer_target, renderer.secondary_framebuffer_object());
			}
			if (renderer.current_program() != renderer.font_program())
			{
				renderer.current_program(renderer.font_program());
				glUseProgram(renderer.font_program());
			}
			float left_x = (x / 320.0f) - 1.0f;
			float right_x = ((x + 8) / 320.0f) - 1.0f;
			float up_y = 1.0f - (y / 160.0f);
			float down_y = 1.0f - ((y + 8) / 160.0f);
			char current_character = character - 32;
			float tex_left_x = (current_character % 16 * 8) / 128.0f;
			float tex_right_x = ((current_character % 16 * 8) + 8) / 128.0f;
			float tex_up_y = 1.0f - ((current_character / 16 * 8) / 64.0f);
			float tex_down_y = 1.0f - (((current_character / 16 * 8) + 8) / 64.0f);
			std::array<Vertex, 4> vertices = {
				Vertex { { left_x, up_y }, { tex_left_x, tex_up_y }, renderer.font_color() },
				Vertex { { right_x, up_y }, { tex_right_x, tex_up_y }, renderer.font_color() },
				Vertex { { left_x, down_y }, { tex_left_x, tex_down_y }, renderer.font_color() },
				Vertex { { right_x, down_y }, { tex_right_x, tex_down_y }, renderer.font_color() }
			};
			glBufferSubData(GL_ARRAY_BUFFER, 0, vertices.size() * sizeof(Vertex), vertices.data());
			glDrawElements(GL_TRIANGLES, indices.size(), GL_UNSIGNED_SHORT, reinterpret_cast<void *>(0));
			glBufferSubData(GL_ARRAY_BUFFER, 0, default_vertices_buffer_size, default_vertices.data());
		}

		template <typename RendererType, bool DrawFramebufferTarget> requires HasFontProgram<RendererType> && HasCurrentProgram<RendererType> && HasMenuFontTexture<RendererType>
		&& HasCurrentTexture<RendererType> && HasSecondaryFramebufferObject<RendererType> && HasCurrentFramebufferObject<RendererType>
		void DrawText(RendererType &renderer, std::string text, int32_t x, int32_t y)
		{
			constexpr GLuint framebuffer_target = (DrawFramebufferTarget ? GL_DRAW_FRAMEBUFFER : GL_FRAMEBUFFER);
			if (renderer.current_texture() != renderer.menu_font_texture())
			{
				renderer.current_texture(renderer.menu_font_texture());
				glBindTexture(GL_TEXTURE_2D, renderer.menu_font_texture());
			}
			if (renderer.current_framebuffer_object() != renderer.secondary_framebuffer_object())
			{
				renderer.current_framebuffer_object(renderer.secondary_framebuffer_object());
				glBindFramebuffer(framebuffer_target, renderer.secondary_framebuffer_object());
			}
			if (renderer.current_program() != renderer.font_program())
			{
				renderer.current_program(renderer.font_program());
				glUseProgram(renderer.font_program());
			}
			float up_y = 1.0f - (y / 160.0f);
			float down_y = 1.0f - ((y + 8) / 160.0f);
			size_t text_length = text.size();
			size_t text_vertex_count = 4 * text.size();
			std::array<Vertex, vertex_count> vertices;
			for (size_t i = 0; i < text_length; ++i)
			{
				if (text[i] < 32 || text[i] > 126)
				{
					text_vertex_count -= 4;
					continue;
				}
				float left_x = ((x + (i * 8)) / 320.0f) - 1.0f;
				float right_x = ((x + (i * 8) + 8) / 320.0f) - 1.0f;
				char current_character = text[i] - 32;
				float tex_left_x = (current_character % 16 * 8) / 128.0f;
				float tex_right_x = ((current_character % 16 * 8) + 8) / 128.0f;
				float tex_up_y = 1.0f - ((current_character / 16 * 8) / 64.0f);
				float tex_down_y = 1.0f - (((current_character / 16 * 8) + 8) / 64.0f);
				size_t current_vertex = i * 4;
				vertices[current_vertex] = Vertex { { left_x, up_y }, { tex_left_x, tex_up_y } };
				vertices[current_vertex + 1] = Vertex { { right_x, up_y }, { tex_right_x, tex_up_y } };
				vertices[current_vertex + 2] = Vertex { { left_x, down_y }, { tex_left_x, tex_down_y } };
				vertices[current_vertex + 3] = Vertex { { right_x, down_y }, { tex_right_x, tex_down_y } };
			}
			glBufferSubData(GL_ARRAY_BUFFER, 0, text_vertex_count * sizeof(Vertex), vertices.data());
			glDrawElements(GL_TRIANGLES, indices.size(), GL_UNSIGNED_SHORT, reinterpret_cast<void *>(0));
			glBufferSubData(GL_ARRAY_BUFFER, 0, text_vertex_count * sizeof(Vertex), renderer.vertices().data());
		}
	}
}
