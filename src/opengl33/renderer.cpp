#include "opengl33/renderer.hpp"
#include "opengl33/shaders.hpp"
#include <algorithm>
#include <fstream>
#include <GL/glew.h>
#include <fmt/core.h>
#include <msbtfont/msbtfont.h>

StarCHIP8::OpenGL::OpenGL33::Renderer::Renderer(FontControlData font_ctrl, std::array<Vertex, vertex_count> vertices, GLuint PrimaryVertexShader, GLuint SecondaryFramebufferFragmentShader,
	GLuint FontFragmentShader, GLuint MachineFragmentShader, GLuint SecondaryFramebufferProgram, GLuint FontProgram, GLuint MachineProgram, GLuint VAO, GLuint VBO, GLuint IBO,
	GLuint FontControlUBO, GLuint SecondaryFramebufferTexture, GLuint MenuFontTexture, GLuint DisplayTexture, GLuint SFBO, std::vector<GLuint> &&compiled_shaders,
	std::vector<GLuint> &&linked_programs, std::vector<GLuint> &&generated_buffer_objects, std::vector<GLuint> &&generated_textures) :
	font_ctrl(font_ctrl), current_vertex_(0), vertices_(vertices), CurrentDisplayType(DisplayType::Emulator), PrimaryVertexShaderId(PrimaryVertexShaderId),
	SecondaryFramebufferFragmentShaderId(SecondaryFramebufferFragmentShader), FontFragmentShaderId(FontFragmentShader), MachineFragmentShaderId(MachineFragmentShader),
	SecondaryFramebufferProgramId(SecondaryFramebufferProgram), FontProgramId(FontProgram), MachineProgramId(MachineProgram), CurrentProgramId(SecondaryFramebufferProgramId), VAOId(VAO),
	BoundVAOId(VAO), VBOId(VBO), BoundVBOId(BoundVBOId), IBOId(IBO), BoundIBOId(IBO), FontControlUBOId(FontControlUBO), BoundUBOId(FontControlUBO),
	SecondaryFramebufferTextureId(SecondaryFramebufferTexture), MenuFontTextureId(MenuFontTexture), DisplayTextureId(DisplayTexture), CurrentTextureId(SecondaryFramebufferTextureId),
	SFBOId(SFBO), CurrentFBOId(0), vertex_attribs{true, true, true}, compiled_shaders_(compiled_shaders), linked_programs_(linked_programs), generated_buffer_objects_(generated_buffer_objects),
	generated_textures_(generated_textures)
{
	// std::fill(display_buffer.begin(), display_buffer.end(), ColorData<uint8_t> { 0, 0, 0, 255 });
}

StarCHIP8::OpenGL::OpenGL33::Renderer::Renderer(Renderer&& SrcRenderer)
{
	CurrentDisplayType = SrcRenderer.CurrentDisplayType;
	font_ctrl = SrcRenderer.font_ctrl;
	current_vertex_ = SrcRenderer.current_vertex_;
	vertices_ = std::move(SrcRenderer.vertices_);
	// display_buffer = std::move(SrcRenderer.display_buffer);
	PrimaryVertexShaderId = SrcRenderer.PrimaryVertexShaderId;
	SrcRenderer.PrimaryVertexShaderId = 0;
	SecondaryFramebufferFragmentShaderId = SrcRenderer.SecondaryFramebufferFragmentShaderId;
	SrcRenderer.SecondaryFramebufferFragmentShaderId = 0;
	FontFragmentShaderId = SrcRenderer.FontFragmentShaderId;
	SrcRenderer.FontFragmentShaderId = 0;
	MachineFragmentShaderId = SrcRenderer.MachineFragmentShaderId;
	SrcRenderer.MachineFragmentShaderId = 0;
	SecondaryFramebufferProgramId = SrcRenderer.SecondaryFramebufferProgramId;
	SrcRenderer.SecondaryFramebufferProgramId = 0;
	FontProgramId = SrcRenderer.FontProgramId;
	SrcRenderer.FontProgramId = 0;
	MachineProgramId = SrcRenderer.MachineProgramId;
	SrcRenderer.MachineProgramId = 0;
	CurrentProgramId = SrcRenderer.CurrentProgramId;
	SrcRenderer.CurrentProgramId = 0;
	SecondaryFramebufferTextureId = SrcRenderer.SecondaryFramebufferTextureId;
	SrcRenderer.SecondaryFramebufferTextureId = 0;
	MenuFontTextureId = SrcRenderer.MenuFontTextureId;
	SrcRenderer.MenuFontTextureId = 0;
	DisplayTextureId = SrcRenderer.DisplayTextureId;
	SrcRenderer.DisplayTextureId = 0;
	CurrentTextureId = SrcRenderer.CurrentTextureId;
	SrcRenderer.CurrentTextureId = 0;
	VAOId = SrcRenderer.VAOId;
	SrcRenderer.VAOId = 0;
	BoundVAOId = SrcRenderer.BoundVAOId;
	SrcRenderer.BoundVAOId = 0;
	VBOId = SrcRenderer.VBOId;
	SrcRenderer.VBOId = 0;
	BoundVBOId = SrcRenderer.BoundVBOId;
	SrcRenderer.BoundVBOId = 0;
	IBOId = SrcRenderer.IBOId;
	SrcRenderer.IBOId = 0;
	BoundIBOId = SrcRenderer.BoundIBOId;
	SrcRenderer.BoundIBOId = 0;
	FontControlUBOId = SrcRenderer.FontControlUBOId;
	SrcRenderer.FontControlUBOId = 0;
	BoundUBOId = SrcRenderer.BoundUBOId;
	SrcRenderer.BoundUBOId = 0;
	SFBOId = SrcRenderer.SFBOId;
	SrcRenderer.SFBOId = 0;
	CurrentFBOId = SrcRenderer.CurrentFBOId;
	SrcRenderer.CurrentFBOId = 0;
	vertex_attribs = SrcRenderer.vertex_attribs;
	std::fill(SrcRenderer.vertex_attribs.begin(), SrcRenderer.vertex_attribs.end(), false);
	compiled_shaders_ = std::move(SrcRenderer.compiled_shaders_);
	linked_programs_ = std::move(SrcRenderer.linked_programs_);
	generated_buffer_objects_ = std::move(SrcRenderer.generated_buffer_objects_);
	generated_textures_ = std::move(SrcRenderer.generated_textures_);
}

StarCHIP8::OpenGL::OpenGL33::Renderer::~Renderer()
{
	if (CurrentProgramId != 0)
	{
		glUseProgram(0);
	}
	if (SFBOId != 0)
	{
		glDeleteFramebuffers(1, &SFBOId);
	}
	for (size_t i = 0; i < vertex_attribs.size(); ++i)
	{
		if (vertex_attribs[i])
		{
			glDisableVertexAttribArray(i);
		}
	}
	if (BoundVAOId != 0)
	{
		glBindVertexArray(0);
	}
	if (VAOId != 0)
	{
		glDeleteVertexArrays(1, &VAOId);
	}
	PerformCleanup(*this);
}

std::expected<StarCHIP8::OpenGL::OpenGL33::Renderer, StarCHIP8::OpenGL::OpenGL33::RendererError> StarCHIP8::OpenGL::OpenGL33::Renderer::CreateRenderer()
{
	glewInit();
	GLuint PrimaryVertexShaderId = 0, SecondaryFramebufferFragmentShaderId = 0, FontFragmentShaderId = 0, MachineFragmentShaderId = 0;
	GLuint SecondaryFramebufferProgramId = 0, FontProgramId = 0, MachineProgramId = 0;
	GLuint VAOId = 0;
	GLuint VBOId = 0;
	GLuint IBOId = 0;
	GLuint FontControlUBOId = 0;
	FontControlData font_ctrl = { ColorData <float> { 0.0f, 0.0f, 0.0f, 1.0f }, 0x00000000 };
	std::array<Vertex, vertex_count> vertices;
	std::fill(vertices.begin(), vertices.end(), Vertex{ { 0.0f, 0.0f },{ 0.0f, 0.0f } });
	std::copy(default_vertices.begin(), default_vertices.end(), &vertices[0]);
	GLuint SecondaryFramebufferTextureId = 0, MenuFontTextureId = 0, DisplayTextureId = 0;
	GLuint SFBOId = 0;
	std::vector<GLuint> shader_list;
	std::vector<GLuint> compiled_shader_list;
	std::vector<GLuint> linked_program_list;
	std::vector<GLuint> generated_buffer_objects_list;
	std::vector<GLuint> generated_textures_list;
	auto PerformCleanup = [&VAOId, &compiled_shader_list, &linked_program_list, &generated_buffer_objects_list, &generated_textures_list]() {
		if (VAOId != 0)
		{
			glDeleteVertexArrays(1, &VAOId);
		}
		for (auto& i : generated_textures_list)
		{
			glDeleteTextures(1, &i);
		}
		for (auto& i : generated_buffer_objects_list)
		{
			glDeleteBuffers(1, &i);
		}
		for (auto& i : linked_program_list)
		{
			glDeleteProgram(i);
		}
		for (auto& i : compiled_shader_list)
		{
			glDeleteShader(i);
		}
	};
	if (!CompileShader(PrimaryVertexShaderId, Shader::PrimaryVertexShader))
	{
		return std::unexpected<RendererError>(RendererError::PrimaryVertexShaderCompilationFailed);
	}
	compiled_shader_list.push_back(PrimaryVertexShaderId);
	if (!CompileShader(SecondaryFramebufferFragmentShaderId, Shader::SecondaryFramebufferFragmentShader))
	{
		PerformCleanup();
		return std::unexpected<RendererError>(RendererError::SecondaryFramebufferFragmentShaderCompilationFailed);
	}
	compiled_shader_list.push_back(SecondaryFramebufferFragmentShaderId);
	if (!CompileShader(FontFragmentShaderId, Shader::FontFragmentShader))
	{
		PerformCleanup();
		return std::unexpected<RendererError>(RendererError::FontFragmentShaderCompilationFailed);
	}
	compiled_shader_list.push_back(FontFragmentShaderId);
	if (!CompileShader(MachineFragmentShaderId, Shader::MachineFragmentShader))
	{
		PerformCleanup();
		return std::unexpected<RendererError>(RendererError::MachineFragmentShaderCompilationFailed);
	}
	compiled_shader_list.push_back(MachineFragmentShaderId);
	shader_list.push_back(PrimaryVertexShaderId);
	shader_list.push_back(SecondaryFramebufferFragmentShaderId);
	if (!LinkProgram("Secondary Framebuffer Program", SecondaryFramebufferProgramId, std::move(shader_list)))
	{
		PerformCleanup();
		return std::unexpected<RendererError>(RendererError::SecondaryFramebufferProgramLinkFailed);
	}
	linked_program_list.push_back(SecondaryFramebufferProgramId);
	shader_list.push_back(PrimaryVertexShaderId);
	shader_list.push_back(FontFragmentShaderId);
	if (!LinkProgram("Font Program", FontProgramId, std::move(shader_list)))
	{
		PerformCleanup();
		return std::unexpected<RendererError>(RendererError::FontProgramLinkFailed);
	}
	linked_program_list.push_back(FontProgramId);
	shader_list.push_back(PrimaryVertexShaderId);
	shader_list.push_back(MachineFragmentShaderId);
	if (!LinkProgram("Machine Program", MachineProgramId, std::move(shader_list)))
	{
		PerformCleanup();
		return std::unexpected<RendererError>(RendererError::MachineProgramLinkFailed);
	}
	linked_program_list.push_back(MachineProgramId);
	glGenVertexArrays(1, &VAOId);
	glGenBuffers(1, &VBOId);
	glGenBuffers(1, &IBOId);
	glGenBuffers(1, &FontControlUBOId);
	generated_buffer_objects_list.push_back(VBOId);
	generated_buffer_objects_list.push_back(IBOId);
	generated_buffer_objects_list.push_back(FontControlUBOId);
	glBindVertexArray(VAOId);
	glBindBuffer(GL_ARRAY_BUFFER, VBOId);
	glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(Vertex), vertices.data(), GL_DYNAMIC_DRAW);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, IBOId);
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices_buffer_size, indices.data(), GL_STATIC_DRAW);
	glBindBufferRange(GL_UNIFORM_BUFFER, 0, FontControlUBOId, 0, sizeof(FontControlData));
	glBufferData(GL_UNIFORM_BUFFER, sizeof(font_ctrl), &font_ctrl, GL_STATIC_DRAW);
	glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), reinterpret_cast<void*>(0));
	glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), reinterpret_cast<void*>(sizeof(float) * 2));
	glEnableVertexAttribArray(0);
	glEnableVertexAttribArray(1);
	glEnableVertexAttribArray(2);
	glGenTextures(1, &SecondaryFramebufferTextureId);
	glGenTextures(1, &MenuFontTextureId);
	glGenTextures(1, &DisplayTextureId);
	generated_textures_list.push_back(SecondaryFramebufferTextureId);
	generated_textures_list.push_back(MenuFontTextureId);
	generated_textures_list.push_back(DisplayTextureId);
	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, SecondaryFramebufferTextureId);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
	if (GLEW_ARB_texture_storage)
	{
		glTexStorage2D(GL_TEXTURE_2D, 1, GL_RGBA8, 1280, 640);
	}
	else
	{
		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8, 1280, 640, 0, GL_RGBA, GL_FLOAT, nullptr);
	}
	glBindTexture(GL_TEXTURE_2D, MenuFontTextureId);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
	if (GLEW_ARB_texture_storage)
	{
		glTexStorage2D(GL_TEXTURE_2D, 1, GL_R8UI, 128, 64);
	}
	else
	{
		glTexImage2D(GL_TEXTURE_2D, 0, GL_R8UI, 128, 64, 0, GL_RED, GL_UNSIGNED_BYTE, nullptr);
	}
	{
		fmt::print("Loading Menu Font...\n");
		std::ifstream vipr_font_file("vipr_menu_font.mbft", std::ios::binary);
		if (vipr_font_file.fail())
		{
			fmt::print("Unable to load 'vipr_menu_font.mbft'.\n");
			PerformCleanup();
			return std::unexpected<RendererError>(RendererError::VIPRFontLoadFailed);
		}
		msbtfont_header header;
		msbtfont_filedata filedata;
		vipr_font_file.read(reinterpret_cast<char*>(&header), sizeof(header));
		msbtfont_create_filedata(&header, &filedata);
		vipr_font_file.read(reinterpret_cast<char*>(filedata.data), filedata.size);
		constexpr msbtfont_surface_descriptor surface_descriptor = 
		{
			msbtfont_rect { 128, 64, 0, 0 },
			MSBTFONT_SURFACE_FORMAT_8,
			MSBTFONT_SURFACE_ORIGIN_LOWERLEFT
		};
		size_t surface_memory_req = msbtfont_get_surface_memory_requirement(&surface_descriptor);
		std::vector<uint8_t> font_surface(surface_memory_req);
		msbtfont_copy_to_surface(&header, &filedata, 16, 0, &surface_descriptor, font_surface.data());
		glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, 128, 64, GL_RED_INTEGER, GL_UNSIGNED_BYTE, font_surface.data());
		msbtfont_delete_filedata(&filedata);
	}
	glBindTexture(GL_TEXTURE_2D, DisplayTextureId);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
	if (GLEW_ARB_texture_storage)
	{
		glTexStorage2D(GL_TEXTURE_2D, 1, GL_RGBA8UI, DisplayResolution.width, DisplayResolution.height);
	}
	else
	{
		glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA8UI, DisplayResolution.width, DisplayResolution.height, 0, GL_RGBA8, GL_UNSIGNED_BYTE, nullptr);
	}
	glBindTexture(GL_TEXTURE_2D, SecondaryFramebufferTextureId);
	glGenFramebuffers(1, &SFBOId);
	glBindFramebuffer(GL_DRAW_FRAMEBUFFER, SFBOId);
	glFramebufferTexture2D(GL_DRAW_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, SecondaryFramebufferTextureId, 0);
	glBindFramebuffer(GL_DRAW_FRAMEBUFFER, 0);
	glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
	glViewport(0, 0, 1280, 640);
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
	glUseProgram(SecondaryFramebufferProgramId);
	return Renderer(font_ctrl, vertices, PrimaryVertexShaderId, SecondaryFramebufferFragmentShaderId, FontFragmentShaderId, MachineFragmentShaderId, SecondaryFramebufferProgramId,
		FontProgramId, MachineProgramId, VAOId, VBOId, IBOId, FontControlUBOId, SecondaryFramebufferTextureId, MenuFontTextureId, DisplayTextureId, SFBOId, std::move(compiled_shader_list),
		std::move(linked_program_list), std::move(generated_buffer_objects_list), std::move(generated_textures_list));
}

/*
void StarCHIP8::OpenGL::OpenGL33::Renderer::Render()
{
	if (CurrentFBOId != 0)
	{
		CurrentFBOId = 0;
		glBindFramebuffer(GL_DRAW_FRAMEBUFFER, 0);
	}
	switch (CurrentDisplayType)
	{
		case DisplayType::Emulator:
		{
			if (CurrentProgramId != SecondaryFramebufferProgramId)
			{
				CurrentProgramId = SecondaryFramebufferProgramId;
				glUseProgram(SecondaryFramebufferProgramId);
			}
			if (CurrentTextureId != SecondaryFramebufferTextureId)
			{
				CurrentTextureId = SecondaryFramebufferTextureId;
				glBindTexture(GL_TEXTURE_2D, SecondaryFramebufferTextureId);
			}
			break;
		}
		case DisplayType::Machine:
		{
			if (CurrentProgramId != MachineProgramId)
			{
				CurrentProgramId = MachineProgramId;
				glUseProgram(MachineProgramId);
			}
			if (CurrentTextureId != DisplayTextureId)
			{
				CurrentTextureId = DisplayTextureId;
				glBindTexture(GL_TEXTURE_2D, DisplayTextureId);
			}
			break;
		}
	}
	glClear(GL_COLOR_BUFFER_BIT);
	glDrawElements(GL_TRIANGLES, indices.size(), GL_UNSIGNED_BYTE, reinterpret_cast<void*>(0));
}
*/

/*
void StarCHIP8::OpenGL::OpenGL33::Renderer::ClearDisplay()
{
	if (CurrentTextureId != DisplayTextureId)
	{
		CurrentTextureId = DisplayTextureId;
		glBindTexture(GL_TEXTURE_2D, DisplayTextureId);
	}
	std::fill(display_buffer.begin(), display_buffer.end(), ColorData<uint8_t> { 0, 0, 0, 255 });
	glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, DisplayResolution.width, DisplayResolution.height, GL_RGBA, GL_UNSIGNED_BYTE, display_buffer.data());
}
*/