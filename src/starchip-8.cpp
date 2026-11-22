#include "starchip-8.hpp"
#include "renderer_support.hpp"
#include <SDL3/SDL_main.h>
#include <fmt/core.h>
#include <array>
#include <string>

StarCHIP8::Application::Application(GUI::Menu &&MainMenu, GUI::Menu &&EmulatorOptionsMenu) : MainWindow(nullptr), MainContext(nullptr), refresh_accumulator(0.0),
current_operation_mode(OperationMode::Menu), current_menu_(MenuType::Main), exit_(false), MainMenu(MainMenu), EmulatorOptionsMenu(EmulatorOptionsMenu)
{
}

StarCHIP8::Application::Application(Application &&App)
{
	MainWindow = std::move(App.MainWindow);
	MainContext = std::move(App.MainContext);
	CurrentRendererType = App.CurrentRendererType;
	current_operation_mode = App.current_operation_mode;
	current_menu_ = App.current_menu_;
	exit_ = App.exit_;
	MainMenu = std::move(App.MainMenu);
	EmulatorOptionsMenu = std::move(App.EmulatorOptionsMenu);
}

StarCHIP8::Application::~Application()
{
	SDL_Quit();
}

std::expected<StarCHIP8::Application, StarCHIP8::ApplicationError> StarCHIP8::Application::StartApplication()
{
	constexpr GUI::ColorData main_menu_item_color = GUI::ColorData{ 0xA0, 0xA0, 0xA0 };
	constexpr GUI::ColorData main_menu_item_select_color = GUI::ColorData{ 0xA0, 0x00, 0x00 };
	constexpr GUI::ColorData main_menu_item_disabled_color = GUI::ColorData{ 0x40, 0x40, 0x40 };
	fmt::print("Initializing SDL...\n");
	if (!SDL_Init(SDL_INIT_AUDIO | SDL_INIT_VIDEO))
	{
		return std::unexpected(ApplicationError::SDLInitializationFailed);
	}
	std::vector<char> VersionStr = {};
	fmt::format_to(std::back_inserter(VersionStr), "{}.{}.{}", Version.major, Version.minor, Version.patch);
	GUI::Menu MainMenu =
	{
		0, 30,
		std::vector<GUI::StaticElementData> {
			GUI::StaticElementData
			{
				GUI::StaticElementType::Text,
				GUI::Text{ "StarCHIP-8", 260, 0, GUI::ColorData{ 0xC0, 0xC0, 0xC0 }, false }
			},
			GUI::StaticElementData
			{
				GUI::StaticElementType::Text,
				GUI::Text{ "By Joshua A. Moss", 216, 10, GUI::ColorData{ 0x80, 0x80, 0x80 }, false }
			},
			GUI::StaticElementData
			{
				GUI::StaticElementType::Text,
				GUI::Text{ CoreName, 0, 280, GUI::ColorData{ 0xC0, 0xC0, 0x00 }, false }
			},
			GUI::StaticElementData
			{
				GUI::StaticElementType::Text,
				GUI::Text{ VersionStr.data(), 640 - ((static_cast<int>(VersionStr.size()) - 1) * 10), 280, GUI::ColorData{0x40, 0x40, 0xC0}, false }
			}
		},
		std::vector<GUI::SelectableElementData> {
			GUI::SelectableElementData
			{
				GUI::SelectableElementType::Button,
				GUI::Button{ "Switch to Machine", 220, 50, main_menu_item_color, main_menu_item_select_color, main_menu_item_disabled_color, -1, true, false, false }
			},
			GUI::SelectableElementData
			{
				GUI::SelectableElementType::Button,
				GUI::Button{ "Load ROM", 220, 60, main_menu_item_color, main_menu_item_select_color, main_menu_item_disabled_color, -1, false, false, false }
			},
			GUI::SelectableElementData
			{
				GUI::SelectableElementType::Button,
				GUI::Button{ "Emulator Options", 220, 70, main_menu_item_color, main_menu_item_select_color, main_menu_item_disabled_color, static_cast<int16_t>(MainMenuActivateEvent::EnterEmulatorOptions), false, false, false}
			},
			GUI::SelectableElementData
			{
				GUI::SelectableElementType::Button,
				GUI::Button{ "Exit Emulator", 220, 80, main_menu_item_color, main_menu_item_select_color, main_menu_item_disabled_color, static_cast<int16_t>(MainMenuActivateEvent::ExitEmulator), false, false, false }
			}
		},
		0, false
	};

	std::vector<std::string> RendererOptions;
	if constexpr (RendererSupport.OpenGL21)
	{
		RendererOptions.push_back("OpenGL 2.1");
	}
	if constexpr (RendererSupport.OpenGL33)
	{
		RendererOptions.push_back("OpenGL 3.3");
	}
	if constexpr (RendererSupport.OpenGLES2)
	{
		RendererOptions.push_back("OpenGL ES 2.0");
	}
	if constexpr (RendererSupport.OpenGLES3)
	{
		RendererOptions.push_back("OpenGL ES 3.0");
	}

	GUI::Menu EmulatorOptionsMenu = {
		160, 30,
		std::vector<GUI::StaticElementData>
		{
			GUI::StaticElementData
			{
				GUI::StaticElementType::Text,
				GUI::Text{ "Emulator Options", 90, 0, GUI::ColorData{ 0xC0, 0xC0, 0xC0 }, false }
			}
		},
		std::vector<GUI::SelectableElementData>
		{
			GUI::SelectableElementData
			{
				GUI::SelectableElementType::MultiChoice,
				GUI::MultiChoice{ "Current Renderer", 60, 60, main_menu_item_color, main_menu_item_select_color, GUI::ColorData{ 0x00, 0x00, 0xC0 }, 0, std::move(RendererOptions), static_cast<int16_t>(EmulatorOptionsMenuChangedEvent::RendererChanged), -1, true, false}
			},
			GUI::SelectableElementData
			{
				GUI::SelectableElementType::Button,
				GUI::Button{ "Commit Changes", 60, 90, main_menu_item_color, main_menu_item_select_color, main_menu_item_disabled_color, -1, false, true, false }
			},
			GUI::SelectableElementData
			{
				GUI::SelectableElementType::Button,
				GUI::Button{ "Return to Main Menu", 60, 100, main_menu_item_color, main_menu_item_select_color, main_menu_item_disabled_color, static_cast<int16_t>(EmulatorOptionsMenuActivateEvent::ReturnToMainMenu), false, false, false }
			}
		},
		0, false
	};
	return Application(std::move(MainMenu), std::move(EmulatorOptionsMenu));
}

int32_t StarCHIP8::Application::Run()
{
	bool window_created = false;
	if constexpr (StarCHIP8::SupportedRendererTypes.size() > 1)
	{
		for (size_t i = 0; i < SupportedRendererTypes.size(); ++i)
		{
			window_created = CreateWindow(SupportedRendererTypes[i]);
			if (window_created)
			{
				break;
			}
		}
	}
	else if constexpr (StarCHIP8::SupportedRendererTypes.size() == 1)
	{
		window_created = CreateWindow(SupportedRendererTypes[0]);
	}
	if (!window_created)
	{
		return -1;
	}
	switch (CurrentRendererType)
	{
		case RendererType::OpenGL_21:
		{
			break;
		}
		case RendererType::OpenGL_33:
		{
			if constexpr (RendererSupport.OpenGL33)
			{
				std::expected<OpenGL::OpenGL33::Renderer, OpenGL::OpenGL33::RendererError> RenderVal = OpenGL::OpenGL33::Renderer::CreateRenderer();
				if (!RenderVal.has_value())
				{
					return -1;
				}
				CurrentRenderer = std::make_unique<OpenGL::OpenGL33::Renderer>(std::move(RenderVal.value()));
				fmt::print("Renderer successfully created.\n");
				GUI::MultiChoice& CurrentRendererOption = std::get<GUI::MultiChoice>(EmulatorOptionsMenu.selectable_element_list[0].element);
				for (size_t i = 0; i < CurrentRendererOption.choice_list.size(); ++i)
				{
					if (CurrentRendererOption.choice_list[i] == "OpenGL 3.3")
					{
						CurrentRendererOption.current_choice = i;
						break;
					}
				}
				SDL_GL_SetSwapInterval(0);
			}
			break;
		}
	}
	DrawCurrentMenu();
	current_tp = std::chrono::high_resolution_clock::now();
	SDL_Event event;
	while (!exit_)
	{
		while (SDL_PollEvent(&event))
		{
			switch (event.type)
			{
				case SDL_EVENT_KEY_DOWN:
				{
					switch (current_operation_mode)
					{
						case OperationMode::Menu:
						{
							MenuKeyDown KeyDown;
							KeyDown(*this, event.key.scancode, event.key.mod);
							break;
						}
					}
					break;
				}
				case SDL_EVENT_KEY_UP:
				{
					switch (current_operation_mode)
					{
						case OperationMode::Menu:
						{
							MenuKeyUp KeyUp;
							KeyUp(*this, event.key.scancode, event.key.mod);
							break;
						}
					}
					break;
				}
				case SDL_EVENT_QUIT:
				{
					exit_ = true;
					break;
				}
			}
		}
		std::chrono::high_resolution_clock::time_point next_tp = std::chrono::high_resolution_clock::now();
		std::chrono::nanoseconds time_elapsed = next_tp - current_tp;
		if (time_elapsed.count() > std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::milliseconds(250)).count())
		{
			time_elapsed = std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::milliseconds(250));
		}
		current_tp = next_tp;
		refresh_accumulator += time_elapsed.count();
		if (refresh_accumulator >= std::chrono::nanoseconds(1000000000).count() / RefreshRate)
		{
			uint64_t frame_count = refresh_accumulator / (std::chrono::nanoseconds(1000000000).count() / RefreshRate);
			refresh_accumulator -= frame_count * (std::chrono::nanoseconds(1000000000).count() / RefreshRate);
			switch (CurrentRendererType)
			{
				case RendererType::OpenGL_21:
				{
					break;
				}
				case RendererType::OpenGL_33:
				{
					std::unique_ptr<OpenGL::OpenGL33::Renderer> CurrentRenderer = std::move(std::get<std::unique_ptr<OpenGL::OpenGL33::Renderer>>(this->CurrentRenderer));
					OpenGL::Render<OpenGL::OpenGL33::Renderer, true>(*CurrentRenderer);
					this->CurrentRenderer = std::move(CurrentRenderer);
					SDL_GL_SwapWindow(MainWindow.get());
					break;
				}
			}
		}
	}
	return 0;
}

bool StarCHIP8::Application::CreateWindow(StarCHIP8::RendererType TargetRendererType)
{
	int32_t window_flags = 0x00;
	if (TargetRendererType == RendererType::OpenGL_21 || TargetRendererType == RendererType::OpenGL_33
		|| TargetRendererType == RendererType::OpenGLES_2 || TargetRendererType == RendererType::OpenGLES_3)
	{
		if constexpr (RendererSupport.OpenGL21 || RendererSupport.OpenGL33 || RendererSupport.OpenGLES2 || RendererSupport.OpenGLES3)
		{
			window_flags |= SDL_WINDOW_OPENGL;
			switch (TargetRendererType)
			{
				case RendererType::OpenGL_21:
				{
					if constexpr (RendererSupport.OpenGL21)
					{
						fmt::print("Attemmpting to create a window with OpenGL 2.1 context...\n");
						SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 2);
						SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 1);
					}
					else
					{
						fmt::print("OpenGL 2.1 Support is disabled.\n");
						return false;
					}
					break;
				}
				case RendererType::OpenGL_33:
				{
					if constexpr (RendererSupport.OpenGL33)
					{
						fmt::print("Attempting to create a window with OpenGL 3.3 context...\n");
						SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
						SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
						SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
						SDL_GL_SetAttribute(SDL_GL_CONTEXT_FLAGS, SDL_GL_CONTEXT_FORWARD_COMPATIBLE_FLAG);
					}
					else
					{
						fmt::print("OpenGL 3.3 Support is disabled.\n");
						return false;
					}
					break;
				}
				case RendererType::OpenGLES_2:
				{
					if constexpr (RendererSupport.OpenGLES2)
					{
						fmt::print("Attempting to create a window with OpenGL ES 2.0 context...\n");
						SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 2);
						SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 0);
						SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_ES);
					}
					else
					{
						fmt::print("OpenGL ES 2.0 Support is disabled.\n");
						return false;
					}
					break;
				}
				case RendererType::OpenGLES_3:
				{
					if constexpr (RendererSupport.OpenGLES3)
					{
						fmt::print("Attempting to create a window with OpenGL ES 3.0 context...\n");
						SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
						SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 0);
						SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_ES);
					}
					else
					{
						fmt::print("OpenGL ES 3.0 Support is disabled.\n");
						return false;
					}
					break;
				}
			}
		}
		else
		{
			fmt::print("All OpenGL Support is disabled.\n");
			return false;
		}
	}
	else
	{
		fmt::print("Attempting to create a window...\n");
	}
	MainWindow = Window(SDL_CreateWindow("StarCHIP-8", 1280, 640, window_flags));
	if (MainWindow == nullptr)
	{
		fmt::print("Window Creation Failed:  {}\n", SDL_GetError());
		return false;
	}
	else
	{
		if constexpr (RendererSupport.OpenGL21 || RendererSupport.OpenGL33 || RendererSupport.OpenGLES2 || RendererSupport.OpenGLES3)
		{
			if (TargetRendererType == RendererType::OpenGL_21 || TargetRendererType == RendererType::OpenGL_33
				|| TargetRendererType == RendererType::OpenGLES_2 || TargetRendererType == RendererType::OpenGLES_3)
			{
				MainContext = GLContext(SDL_GL_CreateContext(MainWindow.get()));
				if (MainContext == nullptr)
				{
					fmt::print("GL Context Creation Failed:  {}\n", SDL_GetError());
					return false;
				}
				else
				{
					struct
					{
						int32_t major;
						int32_t minor;
					} ContextInfo = { 0, 0 };
					glGetIntegerv(GL_MAJOR_VERSION, &ContextInfo.major);
					glGetIntegerv(GL_MINOR_VERSION, &ContextInfo.minor);
					if (TargetRendererType == RendererType::OpenGL_21 || TargetRendererType == RendererType::OpenGL_33)
					{
						fmt::print("Window successfully created with an OpenGL {}.{} context.\n", ContextInfo.major, ContextInfo.minor);
					}
					else
					{
						fmt::print("Window successfully created with an OpenGL ES {}.{} context.\n", ContextInfo.major, ContextInfo.minor);
					}
				}
			}
		}
		CurrentRendererType = TargetRendererType;
		return true;
	}
}

int main(int argc, char *argv[])
{
	std::expected<StarCHIP8::Application, StarCHIP8::ApplicationError> AppVal = StarCHIP8::Application::StartApplication();
	if (!AppVal.has_value())
	{
		switch (AppVal.error())
		{
			case StarCHIP8::ApplicationError::SDLInitializationFailed:
			{
				fmt::print("Initialization Failed:  {}\n", SDL_GetError());
				break;
			}
		}
		return -1;
	}
	StarCHIP8::Application MainApp = std::move(AppVal.value());
	return MainApp.Run();
}
