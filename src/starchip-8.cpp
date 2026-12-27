#include "starchip-8.hpp"
#include "renderer_support.hpp"
#include "timing.hpp"
#include <SDL3/SDL_main.h>
#include <fmt/core.h>
#include <array>
#include <string>
#include <filesystem>

StarCHIP8::Application::Application(SDLContext &&AppContext, GUI::Menu &&MainMenu, GUI::Menu &&LoadROMMenu, GUI::Menu &&MachineOptionsMenu, GUI::Menu &&EmulatorOptionsMenu) :
AppContext(std::move(AppContext)), MainWindow(nullptr), MainContext(nullptr), refresh_accumulator(0.0), CurrentRendererType(RendererType::OpenGL_21), CurrentPlaybackDevice(0),
current_operation_mode(OperationMode::Menu), current_menu_(MenuType::Main), main_volume_(0.5f), exit_(false), MainMenu(MainMenu), LoadROMMenu(LoadROMMenu),
MachineOptionsMenu(MachineOptionsMenu), EmulatorOptionsMenu(EmulatorOptionsMenu)
{
}

StarCHIP8::Application::Application(Application &&App)
{
	AppContext = std::move(App.AppContext);
	MainWindow = std::move(App.MainWindow);
	MainContext = std::move(App.MainContext);
	CurrentRendererType = App.CurrentRendererType;
	CurrentPlaybackDevice = App.CurrentPlaybackDevice;
	current_operation_mode = App.current_operation_mode;
	current_menu_ = App.current_menu_;
	main_volume_ = App.main_volume_;
	exit_ = App.exit_;
	App.exit_ = false;
	MainMenu = std::move(App.MainMenu);
	LoadROMMenu = std::move(App.LoadROMMenu);
	MachineOptionsMenu = std::move(App.MachineOptionsMenu);
	EmulatorOptionsMenu = std::move(App.EmulatorOptionsMenu);
}

StarCHIP8::Application::~Application()
{
	if (CurrentPlaybackDevice)
	{
		SDL_CloseAudioDevice(CurrentPlaybackDevice);
	}
}

std::expected<StarCHIP8::Application, StarCHIP8::ApplicationError> StarCHIP8::Application::StartApplication()
{
	constexpr GUI::ColorData main_menu_item_color = GUI::ColorData{ 0xA0, 0xA0, 0xA0 };
	constexpr GUI::ColorData main_menu_item_select_color = GUI::ColorData{ 0xA0, 0x00, 0x00 };
	constexpr GUI::ColorData main_menu_item_disabled_color = GUI::ColorData{ 0x40, 0x40, 0x40 };
	/*
	fmt::print("Initializing SDL...\n");
	if (!SDL_Init(SDL_INIT_AUDIO | SDL_INIT_VIDEO))
	{
		return std::unexpected(ApplicationError::SDLInitializationFailed);
	}
	*/
	SDLContext AppContext;
	ApplicationError AppError = AppContext.Init();
	if (AppError != ApplicationError::NoError)
	{
		return std::unexpected(AppError);
	}
	std::string VersionStr;
	fmt::format_to(std::back_inserter(VersionStr), "{}.{}.{}", Version.major, Version.minor, Version.patch);
	GUI::Menu MainMenu =
	{
		0, 30, 65535,
		std::vector<GUI::StaticElementData> {
			GUI::StaticElementData
			{
				GUI::StaticElementType::Text,
				GUI::Text{ "StarCHIP-8", 256, 0, GUI::ColorData{ 0xC0, 0xC0, 0xC0 }, false }
			},
			GUI::StaticElementData
			{
				GUI::StaticElementType::Text,
				GUI::Text{ "By Joshua A. Moss", 226, 10, GUI::ColorData{ 0x80, 0x80, 0x80 }, false }
			},
			GUI::StaticElementData
			{
				GUI::StaticElementType::Text,
				GUI::Text{ CoreName, 0, 270, GUI::ColorData{ 0xC0, 0xC0, 0x00 }, false }
			},
			GUI::StaticElementData
			{
				GUI::StaticElementType::Status,
				GUI::Status{ "Current ROM", "None", 0, 280, GUI::ColorData{ 0x80, 0x80, 0x80 }, GUI::ColorData{ 0x00, 0x80, 0x80 }, false }
			},
			GUI::StaticElementData
			{
				GUI::StaticElementType::Text,
				GUI::Text{ VersionStr, 640 - ((static_cast<int32_t>(VersionStr.size()) - 1) * 10), 280, GUI::ColorData{0x40, 0x40, 0xC0}, false }
			}
		},
		std::vector<GUI::SelectableElementData> {
			GUI::SelectableElementData
			{
				GUI::SelectableElementType::Button,
				GUI::Button{ "Switch to Machine", 230, 50, main_menu_item_color, main_menu_item_select_color, main_menu_item_disabled_color, static_cast<int16_t>(MainMenuActivateEvent::SwitchToMachine), true, false, false}
			},
			GUI::SelectableElementData
			{
				GUI::SelectableElementType::Button,
				GUI::Button{ "Load ROM", 230, 60, main_menu_item_color, main_menu_item_select_color, main_menu_item_disabled_color, static_cast<int16_t>(MainMenuActivateEvent::EnterLoadROM), false, false, false}
			},
			GUI::SelectableElementData
			{
				GUI::SelectableElementType::Button,
				GUI::Button{ "Machine Options", 230, 70, main_menu_item_color, main_menu_item_select_color, main_menu_item_disabled_color, static_cast<int16_t>(MainMenuActivateEvent::EnterMachineOptions), false, false, false}
			},
			GUI::SelectableElementData
			{
				GUI::SelectableElementType::Button,
				GUI::Button{ "Emulator Options", 230, 80, main_menu_item_color, main_menu_item_select_color, main_menu_item_disabled_color, static_cast<int16_t>(MainMenuActivateEvent::EnterEmulatorOptions), false, false, false}
			},
			GUI::SelectableElementData
			{
				GUI::SelectableElementType::Button,
				GUI::Button{ "Exit Emulator", 230, 90, main_menu_item_color, main_menu_item_select_color, main_menu_item_disabled_color, static_cast<int16_t>(MainMenuActivateEvent::ExitEmulator), false, false, false }
			}
		},
		0, 0, -1, false
	};

	int32_t rom_directory_contents_current_y = 30;

	std::vector<GUI::SelectableElementData> LoadROMDirectoryContents;
	LoadROMDirectoryContents.push_back(
		GUI::SelectableElementData
		{
			GUI::SelectableElementType::Directory,
			GUI::Directory{ "..", 0, rom_directory_contents_current_y, main_menu_item_color, main_menu_item_select_color, static_cast<int16_t>(LoadROMMenuActivateEvent::ChangeDirectory), true}
		}
	);
	rom_directory_contents_current_y += 10;
	for (auto& i : std::filesystem::directory_iterator("."))
	{
		const std::filesystem::path &entry_path = i.path();
		if (i.is_directory())
		{
			LoadROMDirectoryContents.push_back(
				GUI::SelectableElementData
				{
					GUI::SelectableElementType::Directory,
					GUI::Directory{ entry_path.filename().string(), 0, rom_directory_contents_current_y, main_menu_item_color, main_menu_item_select_color, static_cast<int16_t>(LoadROMMenuActivateEvent::ChangeDirectory), false}
				}
			);
			rom_directory_contents_current_y = (LoadROMDirectoryContents.size() % 20) ? rom_directory_contents_current_y + 10 : 30;
		}
		else
		{
			size_t file_size = i.file_size();
			if (file_size <= MaximumROMSize)
			{
				LoadROMDirectoryContents.push_back(
					GUI::SelectableElementData
					{
						GUI::SelectableElementType::File,
						GUI::File{ entry_path.filename().string(), 0, rom_directory_contents_current_y, GUI::ColorData{ 0x00, 0xC0, 0x00 }, GUI::ColorData{ 0xC0, 0x00, 0xC0 }, GUI::ColorData{ 0xC0, 0xC0, 0x00 }, file_size, static_cast<int16_t>(LoadROMMenuActivateEvent::LoadROMFile), false}
					}
				);
				rom_directory_contents_current_y = (LoadROMDirectoryContents.size() % 20) ? rom_directory_contents_current_y + 10 : 30;
			}
		}
	}
	size_t load_rom_menu_page_count = LoadROMDirectoryContents.size() / 20;
	if (LoadROMDirectoryContents.size() % 20)
	{
		++load_rom_menu_page_count;
	}
	std::string LoadROMPageStatus;
	fmt::format_to(std::back_inserter(LoadROMPageStatus), "{}/{}", 1, load_rom_menu_page_count);
	GUI::Menu LoadROMMenu =
	{
		60, 30, 20,
		std::vector<GUI::StaticElementData> {
			GUI::StaticElementData
			{
				GUI::StaticElementType::Text,
				GUI::Text{ "Load ROM", 212, 0, GUI::ColorData{ 0xC0, 0xC0, 0xC0 }, false }
			},
			GUI::StaticElementData
			{
				GUI::StaticElementType::Status,
				GUI::Status{ "Page", std::move(LoadROMPageStatus), 0, 250, GUI::ColorData{ 0xC0, 0xC0, 0xC0 }, GUI::ColorData{ 0x00, 0xC0, 0xC0 }, false }
			}
		},
		std::move(LoadROMDirectoryContents),
		0, 0, static_cast<int16_t>(PageChangeEvent::LoadROMPageChange), false
	};

	GUI::Menu MachineOptionsMenu =
	{
		160, 30, 65535,
		std::vector<GUI::StaticElementData>
		{
			GUI::StaticElementData
			{
				GUI::StaticElementType::Text,
				GUI::Text{ "Machine Options", 90, 0, GUI::ColorData{ 0xC0, 0xC0, 0xC0 }, false }
			}
		},
		std::vector<GUI::SelectableElementData>
		{
			GUI::SelectableElementData
			{
				GUI::SelectableElementType::Value,
				GUI::Value{ "Instructions Per Second ", 0, 50, main_menu_item_color,  main_menu_item_select_color, GUI::ColorData{ 0xC0, 0xC0, 0xC0 }, RefreshRate * 10, RefreshRate, RefreshRate * 5000000, RefreshRate, static_cast<int16_t>(MachineOptionsMenuChangedEvent::IPSChanged), true, false}
			},
			GUI::SelectableElementData
			{
				GUI::SelectableElementType::Value,
				GUI::Value{ "IPS Modifier (Base 10)", 0, 60, main_menu_item_color, main_menu_item_select_color, GUI::ColorData{ 0xC0, 0xC0, 0x00 }, 0, 0, 6, 1, static_cast<int16_t>(MachineOptionsMenuChangedEvent::IPSModifierChanged), false, false}
			},
			GUI::SelectableElementData
			{
				GUI::SelectableElementType::Button,
				GUI::Button{ "Return to Main Menu", 60, 100, main_menu_item_color, main_menu_item_select_color, main_menu_item_disabled_color, static_cast<int16_t>(MachineOptionsMenuActivateEvent::ReturnToMainMenu), false, false }
			}
		},
		0, 0, -1, false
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
		160, 30, 65535,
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
				GUI::MultiChoice{ "Current Renderer", 60, 50, main_menu_item_color, main_menu_item_select_color, GUI::ColorData{ 0x00, 0x00, 0xC0 }, 0, std::move(RendererOptions), static_cast<int16_t>(EmulatorOptionsMenuChangedEvent::RendererChanged), -1, true, false }
			},
			GUI::SelectableElementData
			{
				GUI::SelectableElementType::Value,
				GUI::Value{ "Main Volume", 60, 60, main_menu_item_color, main_menu_item_select_color, GUI::ColorData{ 0xC0, 0xC0, 0xC0 }, 50, 0, 100, 1, static_cast<int32_t>(EmulatorOptionsMenuChangedEvent::MainVolumeChanged), false, false }
			},
			GUI::SelectableElementData
			{
				GUI::SelectableElementType::Button,
				GUI::Button{ "Commit Changes", 60, 110, main_menu_item_color, main_menu_item_select_color, main_menu_item_disabled_color, -1, false, true, false }
			},
			GUI::SelectableElementData
			{
				GUI::SelectableElementType::Button,
				GUI::Button{ "Return to Main Menu", 60, 120, main_menu_item_color, main_menu_item_select_color, main_menu_item_disabled_color, static_cast<int16_t>(EmulatorOptionsMenuActivateEvent::ReturnToMainMenu), false, false, false }
			}
		},
		0, 0, -1, false
	};
	return Application(std::move(AppContext), std::move(MainMenu), std::move(LoadROMMenu), std::move(MachineOptionsMenu), std::move(EmulatorOptionsMenu));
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
		exit_ = true;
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
					exit_ = true;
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
	fmt::print("Opening Playback Audio Device...\n");
	CurrentPlaybackDevice = SDL_OpenAudioDevice(SDL_AUDIO_DEVICE_DEFAULT_PLAYBACK, nullptr);
	if (!CurrentPlaybackDevice)
	{
		fmt::print("Unable to successfully open playback audio device.\n");
	}
	else
	{
		fmt::print("{} opened successfully.\n", SDL_GetAudioDeviceName(CurrentPlaybackDevice));
		SDL_AudioSpec wanted_spec;
		wanted_spec.format = SDL_AUDIO_F32;
		wanted_spec.freq = 192000;
		wanted_spec.channels = 2;
		std::array<SDL_AudioStream*, VoiceCount> VoiceAudioStreamsBindList;
		for (size_t i = 0; i < VoiceAudioStreams.size(); ++i)
		{
			VoiceAudioStreams[i] = AudioStream(SDL_CreateAudioStream(&wanted_spec, nullptr));
			VoiceAudioStreamsBindList[i] = VoiceAudioStreams[i].get();
		}
		SDL_BindAudioStreams(CurrentPlaybackDevice, VoiceAudioStreamsBindList.data(), VoiceCount);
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
						case OperationMode::Machine:
						{
							MachineKeyDown KeyDown;
							KeyDown(*this, event.key.scancode);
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
						case OperationMode::Machine:
						{
							MachineKeyUp KeyUp;
							KeyUp(*this, event.key.scancode);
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
		uint64_t time_elapsed_count = time_elapsed.count();
		current_tp = next_tp;
		if (current_operation_mode == OperationMode::Machine)
		{
			if (Machine.run())
			{
				machine_execution_tick(Machine, VoiceAudioStreams, main_volume_, time_elapsed_count);
			}
		}
		refresh_accumulator += time_elapsed_count;
		if (refresh_accumulator >= RefreshTick)
		{
			uint64_t frame_count = refresh_accumulator / RefreshTick;
			refresh_accumulator -= frame_count * RefreshTick;
			switch (CurrentRendererType)
			{
				case RendererType::OpenGL_21:
				{
					break;
				}
				case RendererType::OpenGL_33:
				{
					std::unique_ptr<OpenGL::OpenGL33::Renderer> CurrentRenderer = std::move(std::get<std::unique_ptr<OpenGL::OpenGL33::Renderer>>(this->CurrentRenderer));
					if (current_operation_mode == OperationMode::Machine)
					{
						OpenGL::WriteToDisplay<OpenGL::OpenGL33::Renderer>(*CurrentRenderer, Machine.display(), Machine.palette());
					}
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
