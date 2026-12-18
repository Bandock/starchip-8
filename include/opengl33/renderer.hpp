#pragma once
#include <cstdint>
#include <array>
#include <vector>
#include <expected>
#include "renderer_base.hpp"
#include "opengl_base.hpp"

namespace StarCHIP8
{
	namespace OpenGL
	{
		namespace OpenGL33
		{
			enum class RendererError
			{
				PrimaryVertexShaderCompilationFailed,
				SecondaryFramebufferFragmentShaderCompilationFailed,
				FontFragmentShaderCompilationFailed,
				MachineFragmentShaderCompilationFailed,
				SecondaryFramebufferProgramLinkFailed,
				FontProgramLinkFailed,
				MachineProgramLinkFailed,
				VIPRFontLoadFailed
			};

			class Renderer
			{
				public:
					Renderer(Renderer&& SrcRenderer);
					~Renderer();

					inline GLuint secondary_framebuffer_program() const
					{
						return SecondaryFramebufferProgramId;
					}

					inline GLuint font_program() const
					{
						return FontProgramId;
					}

					inline GLuint machine_program() const
					{
						return MachineProgramId;
					}

					inline void current_program(GLuint ProgramId)
					{
						CurrentProgramId = ProgramId;
					}

					inline GLuint current_program() const
					{
						return CurrentProgramId;
					}

					inline GLuint secondary_framebuffer_texture() const
					{
						return SecondaryFramebufferTextureId;
					}

					inline GLuint menu_font_texture() const
					{
						return MenuFontTextureId;
					}

					inline GLuint display_texture() const
					{
						return DisplayTextureId;
					}

					inline void current_texture(GLuint TextureId)
					{
						CurrentTextureId = TextureId;
					}

					inline GLuint current_texture() const
					{
						return CurrentTextureId;
					}

					inline GLuint font_control_uniform_buffer_object() const
					{
						return FontControlUBOId;
					}

					inline GLuint secondary_framebuffer_object() const
					{
						return SFBOId;
					}

					inline void current_framebuffer_object(GLuint FBOId)
					{
						CurrentFBOId = FBOId;
					}

					inline GLuint current_framebuffer_object() const
					{
						return CurrentFBOId;
					}

					inline void current_display_type(DisplayType type)
					{
						CurrentDisplayType = type;
					}

					inline DisplayType current_display_type() const
					{
						return CurrentDisplayType;
					}

					inline void font_color(float r, float g, float b)
					{
						font_ctrl.FontColor = { r, g, b, 1.0f };
					}

					inline ColorData<float> font_color() const
					{
						return font_ctrl.FontColor;
					}

					inline void font_flags(uint32_t flags)
					{
						font_ctrl.FontFlags = flags;
					}

					inline uint32_t font_flags() const
					{
						return font_ctrl.FontFlags;
					}

					inline void current_vertex(size_t vertex)
					{
						current_vertex_ = vertex;
					}

					inline uint32_t current_vertex() const
					{
						return current_vertex_;
					}

					inline std::array<Vertex, vertex_count> &vertices()
					{
						return vertices_;
					}

					/*
					inline std::array<ColorData<uint8_t>, DisplayResolution.width * DisplayResolution.height> display() const
					{
						return display_buffer;
					}
					*/

					inline std::vector<GLuint> compiled_shaders() const
					{
						return compiled_shaders_;
					}

					inline std::vector<GLuint> linked_programs() const
					{
						return linked_programs_;
					}

					inline std::vector<GLuint> generated_buffer_objects() const
					{
						return generated_buffer_objects_;
					}

					inline std::vector<GLuint> generated_textures() const
					{
						return generated_textures_;
					}

					static std::expected<Renderer, RendererError> CreateRenderer();
				private:
					Renderer(FontControlData font_ctrl, std::array<Vertex, vertex_count> vertices, GLuint PrimaryVertexShader, GLuint SecondaryFramebufferFragmentShader,
						GLuint FontFragmentShader, GLuint MachineFragmentShader, GLuint SecondaryFramebufferProgram, GLuint FontProgram, GLuint MachineProgram,
						GLuint VAO, GLuint VBO, GLuint IBO, GLuint FontControlUBO, GLuint SecondaryFramebufferTexture, GLuint MenuFontTexture, GLuint DisplayTexture,
						GLuint SFBOId, std::vector<GLuint> &&compiled_shaders, std::vector<GLuint> &&linked_programs, std::vector<GLuint> &&generated_buffer_objects,
						std::vector<GLuint> &&generated_textures);

					// Shaders
					GLuint PrimaryVertexShaderId, SecondaryFramebufferFragmentShaderId,
						FontFragmentShaderId, MachineFragmentShaderId;

					// Programs
					GLuint SecondaryFramebufferProgramId, FontProgramId, MachineProgramId, CurrentProgramId;

					// Vertex Array Objects
					GLuint VAOId, BoundVAOId;
					
					// Vertex Buffer Objects
					GLuint VBOId, BoundVBOId;
					
					// Index Buffer Objects
					GLuint IBOId, BoundIBOId;

					// Uniform Buffer Objects
					GLuint FontControlUBOId, BoundUBOId;

					// Textures
					GLuint SecondaryFramebufferTextureId, MenuFontTextureId, DisplayTextureId, CurrentTextureId;

					// Framebuffer Objects
					GLuint SFBOId, CurrentFBOId;

					DisplayType CurrentDisplayType;
					FontControlData font_ctrl;
					size_t current_vertex_;
					std::array<Vertex, vertex_count> vertices_;
					std::array<bool, 3> vertex_attribs;
					// std::array<ColorData<uint8_t>, DisplayResolution.width* DisplayResolution.height> display_buffer;

					std::vector<GLuint> compiled_shaders_;
					std::vector<GLuint> linked_programs_;
					std::vector<GLuint> generated_buffer_objects_;
					std::vector<GLuint> generated_textures_;
			};

			struct DrawText
			{
				void operator()(Renderer& renderer, std::string text, int32_t x, int32_t y, uint8_t r, uint8_t g, uint8_t b)
				{
					OpenGL::SetFontColor(renderer, r, g, b);
					OpenGL::DrawText<OpenGL33::Renderer, true>(renderer, text, x, y);
				}
			};
		}
	}
}