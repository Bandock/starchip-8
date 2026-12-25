#pragma once

#include <cstdint>
#include <string>
#include <memory>
#include <expected>
#include <concepts>
#include <chrono>
#include <fstream>
#include <filesystem>
#include <SDL3/SDL_main.h>
#include <fmt/core.h>
#include "renderer_type.hpp"
#include "renderer_support.hpp"
#include "current_core.hpp"
#include "machine.hpp"
#include "gui.hpp"

namespace StarCHIP8
{
	struct WindowDeleter
	{
		void operator()(SDL_Window* window)
		{
			SDL_DestroyWindow(window);
			fmt::print("Window successfully destroyed.\n");
		}
	};

	struct ContextDeleter
	{
		void operator()(SDL_GLContext context)
		{
			SDL_GL_DestroyContext(context);
			fmt::print("GL Context successfully destroyed.\n");
		}
	};

	using Window = std::unique_ptr<SDL_Window, WindowDeleter>;
	using GLContext = std::unique_ptr<SDL_GLContextState, ContextDeleter>;

	enum class ApplicationError
	{
		NoError, SDLInitializationFailed, SDLAlreadyInitialized
	};
	
	enum class OperationMode
	{
		Menu, Input, Machine
	};

	enum class MenuType
	{
		Main, LoadROM, MachineOptions, EmulatorOptions
	};

	enum class MainMenuActivateEvent : int16_t
	{
		SwitchToMachine, EnterMachineOptions, EnterEmulatorOptions, EnterLoadROM, ExitEmulator
	};

	enum class LoadROMMenuActivateEvent : int16_t
	{
		ChangeDirectory, LoadROMFile
	};

	enum class PageChangeEvent : int16_t
	{
		LoadROMPageChange
	};

	enum class MachineOptionsMenuChangedEvent : int16_t
	{
		IPSChanged, IPSModifierChanged
	};

	enum class MachineOptionsMenuActivateEvent : int16_t
	{
		ReturnToMainMenu
	};

	enum class EmulatorOptionsMenuChangedEvent : int16_t
	{
		RendererChanged, MainVolumeChanged
	};

	enum class EmulatorOptionsMenuActivateEvent : int16_t
	{
		ReturnToMainMenu
	};

	struct
	{
		uint16_t major;
		uint16_t minor;
		uint16_t patch;
	} const Version = { 0, 1, 0 };

	struct SDLContext
	{
		private:
			inline static bool init = false;
			bool owner = false;

		public:
			SDLContext() = default;
			SDLContext(const SDLContext&) = delete;

			SDLContext(SDLContext&& SrcContext) noexcept : owner(std::exchange(SrcContext.owner, false))
			{
			}

			~SDLContext()
			{
				if (owner && init)
				{
					init = false;
					SDL_Quit();
					fmt::print("SDL Context destroyed.\n");
				}
			}

			SDLContext& operator=(const SDLContext& SrcContext) = delete;

			SDLContext& operator=(SDLContext &&SrcContext) noexcept
			{
				if (this != &SrcContext)
				{
					owner = std::exchange(SrcContext.owner, false);
				}
				return *this;
			}

			inline ApplicationError Init()
			{
				if (!init)
				{
					fmt::print("Initializing SDL...\n");
					if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO))
					{
						return ApplicationError::SDLInitializationFailed;
					}
					else
					{
						init = true;
						owner = true;
						return ApplicationError::NoError;
					}
				}
				else
				{
					return ApplicationError::SDLAlreadyInitialized;
				}
			}
	};

	class Application
	{
		public:
			Application(Application &&App);
			~Application();
			static std::expected<Application, ApplicationError> StartApplication();

			int32_t Run();

			bool CreateWindow(RendererType TargetRendererType);

			inline void DrawCurrentMenu()
			{
				switch (CurrentRendererType)
				{
					case RendererType::OpenGL_21:
					{
						if constexpr (RendererSupport.OpenGL21)
						{
							switch (current_menu_)
							{
								case MenuType::Main:
								{
									break;
								}
							}
						}
						break;
					}
					case RendererType::OpenGL_33:
					{
						if constexpr (RendererSupport.OpenGL33)
						{
							std::unique_ptr<OpenGL::OpenGL33::Renderer> CurrentRenderer = std::move(std::get<std::unique_ptr<OpenGL::OpenGL33::Renderer>>(this->CurrentRenderer));
							OpenGL::ClearSecondaryFramebuffer<OpenGL::OpenGL33::Renderer, true>(*CurrentRenderer);
							switch (current_menu_)
							{
								case MenuType::Main:
								{
									GUI::DrawElement<OpenGL::OpenGL33::Renderer, GUI::Menu, OpenGL::OpenGL33::DrawText>(*CurrentRenderer, MainMenu);
									break;
								}
								case MenuType::LoadROM:
								{
									GUI::DrawElement<OpenGL::OpenGL33::Renderer, GUI::Menu, OpenGL::OpenGL33::DrawText>(*CurrentRenderer, LoadROMMenu);
									break;
								}
								case MenuType::MachineOptions:
								{
									GUI::DrawElement<OpenGL::OpenGL33::Renderer, GUI::Menu, OpenGL::OpenGL33::DrawText>(*CurrentRenderer, MachineOptionsMenu);
									break;
								}
								case MenuType::EmulatorOptions:
								{
									GUI::DrawElement<OpenGL::OpenGL33::Renderer, GUI::Menu, OpenGL::OpenGL33::DrawText>(*CurrentRenderer, EmulatorOptionsMenu);
									break;
								}
							}
							this->CurrentRenderer = std::move(CurrentRenderer);
						}
						break;
					}
				}
			}

			inline RendererType current_renderer_type() const
			{
				return CurrentRendererType;
			}

			inline RendererVariant& current_renderer()
			{
				return CurrentRenderer;
			}

			inline MachineCore& machine()
			{
				return Machine;
			}

			inline void operation_mode(OperationMode mode)
			{
				current_operation_mode = mode;
			}

			inline void current_menu(MenuType menu)
			{
				current_menu_ = menu;
			}

			inline MenuType current_menu() const
			{
				return current_menu_;
			}

			inline void main_volume(float volume)
			{
				main_volume_ = volume;
			}

			inline float main_volume() const
			{
				return main_volume_;
			}

			inline void exit()
			{
				exit_ = true;
			}

			inline GUI::Menu &main_menu()
			{
				return MainMenu;
			}

			inline GUI::Menu &load_rom_menu()
			{
				return LoadROMMenu;
			}

			inline GUI::Menu &machine_options()
			{
				return MachineOptionsMenu;
			}

			inline GUI::Menu &emulator_options()
			{
				return EmulatorOptionsMenu;
			}
		private:
			Application(SDLContext &&AppContext, GUI::Menu &&MainMenu, GUI::Menu &&LoadROMMenu, GUI::Menu &&MachineOptionsMenu, GUI::Menu &&EmulatorOptionsMenu);

			SDLContext AppContext;
			std::chrono::high_resolution_clock::time_point current_tp;
			uint64_t refresh_accumulator;
			Window MainWindow;
			GLContext MainContext;
			RendererType CurrentRendererType;
			RendererVariant CurrentRenderer;
			SDL_AudioDeviceID CurrentPlaybackDevice;
			std::array<AudioStream, VoiceCount> VoiceAudioStreams;
			MachineCore Machine;
			OperationMode current_operation_mode;
			MenuType current_menu_;
			float main_volume_;
			bool exit_;

			GUI::Menu MainMenu, LoadROMMenu, MachineOptionsMenu, EmulatorOptionsMenu;
	};

	struct MenuKeyDown
	{
		void operator()(Application& app, SDL_Scancode scancode, uint16_t modifiers)
		{
			switch (scancode)
			{
				case SDL_SCANCODE_UP:
				{
					GUI::MenuUp MenuUp;
					switch (app.current_menu())
					{
						case MenuType::Main:
						{
							MenuUp(app.main_menu());
							break;
						}
						case MenuType::LoadROM:
						{
							GUI::Menu& LoadROMMenu = app.load_rom_menu();
							PageChangeEvent page_change_event = static_cast<PageChangeEvent>(MenuUp(LoadROMMenu));
							if (page_change_event == PageChangeEvent::LoadROMPageChange)
							{
								size_t page_count = LoadROMMenu.selectable_element_list.size() / LoadROMMenu.selectable_elements_per_page;
								if (LoadROMMenu.selectable_element_list.size() % LoadROMMenu.selectable_elements_per_page)
								{
									++page_count;
								}
								std::string LoadROMPageStatus;
								fmt::format_to(std::back_inserter(LoadROMPageStatus), "{}/{}", LoadROMMenu.current_page + 1, page_count);
								GUI::Status& PageStatus = std::get<GUI::Status>(LoadROMMenu.static_element_list[1].element);
								PageStatus.status = std::move(LoadROMPageStatus);
							}
							break;
						}
						case MenuType::MachineOptions:
						{
							MenuUp(app.machine_options());
						}
						case MenuType::EmulatorOptions:
						{
							MenuUp(app.emulator_options());
							break;
						}
					}
					app.DrawCurrentMenu();
					break;
				}
				case SDL_SCANCODE_DOWN:
				{
					GUI::MenuDown MenuDown;
					switch (app.current_menu())
					{
						case MenuType::Main:
						{
							MenuDown(app.main_menu());
							break;
						}
						case MenuType::LoadROM:
						{
							GUI::Menu& LoadROMMenu = app.load_rom_menu();
							PageChangeEvent page_change_event = static_cast<PageChangeEvent>(MenuDown(LoadROMMenu));
							if (page_change_event == PageChangeEvent::LoadROMPageChange)
							{
								size_t page_count = LoadROMMenu.selectable_element_list.size() / LoadROMMenu.selectable_elements_per_page;
								if (LoadROMMenu.selectable_element_list.size() % LoadROMMenu.selectable_elements_per_page)
								{
									++page_count;
								}
								std::string LoadROMPageStatus;
								fmt::format_to(std::back_inserter(LoadROMPageStatus), "{}/{}", LoadROMMenu.current_page + 1, page_count);
								GUI::Status& PageStatus = std::get<GUI::Status>(LoadROMMenu.static_element_list[1].element);
								PageStatus.status = std::move(LoadROMPageStatus);
							}
							break;
						}
						case MenuType::MachineOptions:
						{
							MenuDown(app.machine_options());
							break;
						}
						case MenuType::EmulatorOptions:
						{
							MenuDown(app.emulator_options());
							break;
						}
					}
					app.DrawCurrentMenu();
					break;
				}
				case SDL_SCANCODE_LEFT:
				{
					GUI::MenuLeft MenuLeft;
					switch (app.current_menu())
					{
						case MenuType::Main:
						{
							break;
						}
						case MenuType::LoadROM:
						{
							break;
						}
						case MenuType::MachineOptions:
						{
							GUI::Menu& MachineOptions = app.machine_options();
							MachineOptionsMenuChangedEvent changed_event = static_cast<MachineOptionsMenuChangedEvent>(MenuLeft(MachineOptions));
							switch (changed_event)
							{
								case MachineOptionsMenuChangedEvent::IPSChanged:
								{
									GUI::Value& InstructionsPerSecond = std::get<GUI::Value>(MachineOptions.selectable_element_list[0].element);
									app.machine().instructions_per_second(static_cast<uint32_t>(InstructionsPerSecond.value));
									break;
								}
								case MachineOptionsMenuChangedEvent::IPSModifierChanged:
								{
									GUI::Value& InstructionsPerSecond = std::get<GUI::Value>(MachineOptions.selectable_element_list[0].element);
									GUI::Value& IPSModifier = std::get<GUI::Value>(MachineOptions.selectable_element_list[1].element);
									int32_t NewIPSModifier = RefreshRate;
									for (int32_t i = 0; i < IPSModifier.value; ++i)
									{
										NewIPSModifier *= 10;
									}
									InstructionsPerSecond.modifier = NewIPSModifier;
									break;
								}
							}
							break;
						}
						case MenuType::EmulatorOptions:
						{
							GUI::Menu& EmulatorOptions = app.emulator_options();
							EmulatorOptionsMenuChangedEvent changed_event = static_cast<EmulatorOptionsMenuChangedEvent>(MenuLeft(EmulatorOptions));
							switch (changed_event)
							{
								case EmulatorOptionsMenuChangedEvent::RendererChanged:
								{
									GUI::Button& CommitChanges = std::get<GUI::Button>(EmulatorOptions.selectable_element_list[2].element);
									CommitChanges.disabled = false;
									break;
								}
								case EmulatorOptionsMenuChangedEvent::MainVolumeChanged:
								{
									GUI::Value& MainVolume = std::get<GUI::Value>(EmulatorOptions.selectable_element_list[1].element);
									app.main_volume(static_cast<float>(MainVolume.value) / 100.0f);
									break;
								}
							}
							break;
						}
					}
					app.DrawCurrentMenu();
					break;
				}
				case SDL_SCANCODE_RIGHT:
				{
					GUI::MenuRight MenuRight;
					switch (app.current_menu())
					{
						case MenuType::Main:
						{
							break;
						}
						case MenuType::LoadROM:
						{
							break;
						}
						case MenuType::MachineOptions:
						{
							GUI::Menu& MachineOptions = app.machine_options();
							MachineOptionsMenuChangedEvent changed_event = static_cast<MachineOptionsMenuChangedEvent>(MenuRight(MachineOptions));
							switch (changed_event)
							{
								case MachineOptionsMenuChangedEvent::IPSChanged:
								{
									GUI::Value& InstructionsPerSecond = std::get<GUI::Value>(MachineOptions.selectable_element_list[0].element);
									app.machine().instructions_per_second(static_cast<uint32_t>(InstructionsPerSecond.value));
									break;
								}
								case MachineOptionsMenuChangedEvent::IPSModifierChanged:
								{
									GUI::Value& InstructionsPerSecond = std::get<GUI::Value>(MachineOptions.selectable_element_list[0].element);
									GUI::Value& IPSModifier = std::get<GUI::Value>(MachineOptions.selectable_element_list[1].element);
									int32_t NewIPSModifier = RefreshRate;
									for (int32_t i = 0; i < IPSModifier.value; ++i)
									{
										NewIPSModifier *= 10;
									}
									InstructionsPerSecond.modifier = NewIPSModifier;
									break;
								}
							}
							break;
						}
						case MenuType::EmulatorOptions:
						{
							GUI::Menu& EmulatorOptions = app.emulator_options();
							EmulatorOptionsMenuChangedEvent changed_event = static_cast<EmulatorOptionsMenuChangedEvent>(MenuRight(EmulatorOptions));
							switch (changed_event)
							{
								case EmulatorOptionsMenuChangedEvent::RendererChanged:
								{
									GUI::Button& CommitChanges = std::get<GUI::Button>(EmulatorOptions.selectable_element_list[2].element);
									CommitChanges.disabled = false;
									break;
								}

								case EmulatorOptionsMenuChangedEvent::MainVolumeChanged:
								{
									GUI::Value& MainVolume = std::get<GUI::Value>(EmulatorOptions.selectable_element_list[1].element);
									app.main_volume(static_cast<float>(MainVolume.value) / 100.0f);
									break;
								}
							}
							break;
						}
					}
					app.DrawCurrentMenu();
					break;
				}
				case SDL_SCANCODE_RETURN:
				{
					GUI::MenuActivate MenuActivate;
					switch (app.current_menu())
					{
						case MenuType::Main:
						{
							MainMenuActivateEvent activate_event = static_cast<MainMenuActivateEvent>(MenuActivate(app.main_menu()));
							switch (activate_event)
							{
								case MainMenuActivateEvent::SwitchToMachine:
								{
									if (app.machine().rom_loaded())
									{
										RendererVariant& CurrentRenderer = app.current_renderer();
										switch (app.current_renderer_type())
										{
											case RendererType::OpenGL_33:
											{
												if constexpr (RendererSupport.OpenGL33)
												{
													std::unique_ptr<OpenGL::OpenGL33::Renderer> Renderer = std::move(std::get<std::unique_ptr<OpenGL::OpenGL33::Renderer>>(CurrentRenderer));
													SetDisplayType(*Renderer, DisplayType::Machine);
													CurrentRenderer = std::move(Renderer);
													app.operation_mode(OperationMode::Machine);
												}
												break;
											}
										}
									}
									break;
								}
								case MainMenuActivateEvent::EnterLoadROM:
								{
									app.current_menu(MenuType::LoadROM);
									app.DrawCurrentMenu();
									break;
								}
								case MainMenuActivateEvent::EnterMachineOptions:
								{
									app.current_menu(MenuType::MachineOptions);
									app.DrawCurrentMenu();
									break;
								}
								case MainMenuActivateEvent::EnterEmulatorOptions:
								{
									app.current_menu(MenuType::EmulatorOptions);
									app.DrawCurrentMenu();
									break;
								}
								case MainMenuActivateEvent::ExitEmulator:
								{
									app.exit();
									break;
								}
							}
							break;
						}
						case MenuType::LoadROM:
						{
							GUI::Menu& LoadROMMenu = app.load_rom_menu();
							LoadROMMenuActivateEvent activate_event = static_cast<LoadROMMenuActivateEvent>(MenuActivate(LoadROMMenu));
							switch (activate_event)
							{
								case LoadROMMenuActivateEvent::ChangeDirectory:
								{
									GUI::Directory& SelectedDirectory = std::get<GUI::Directory>(LoadROMMenu.selectable_element_list[LoadROMMenu.current_selectable_menu_item].element);
									std::filesystem::path current_path = std::filesystem::current_path();
									current_path = current_path / SelectedDirectory.text;
									std::filesystem::current_path(current_path);
									int32_t rom_directory_contents_current_y = 30;

									std::vector<GUI::SelectableElementData> LoadROMDirectoryContents;
									LoadROMDirectoryContents.push_back(
										GUI::SelectableElementData
										{
											GUI::SelectableElementType::Directory,
											GUI::Directory{ "..", 0, rom_directory_contents_current_y, GUI::ColorData{ 0xA0, 0xA0, 0xA0 }, GUI::ColorData{ 0xA0, 0x00, 0x00 }, static_cast<int16_t>(LoadROMMenuActivateEvent::ChangeDirectory), true}
										}
									);
									rom_directory_contents_current_y += 10;
									for (auto& i : std::filesystem::directory_iterator("."))
									{
										const std::filesystem::path& entry_path = i.path();
										if (i.is_directory())
										{
											LoadROMDirectoryContents.push_back(
												GUI::SelectableElementData
												{
													GUI::SelectableElementType::Directory,
													GUI::Directory{ entry_path.filename().string(), 0, rom_directory_contents_current_y, GUI::ColorData{ 0xA0, 0xA0, 0xA0 }, GUI::ColorData{ 0xA0, 0x00, 0x00 }, static_cast<int16_t>(LoadROMMenuActivateEvent::ChangeDirectory), false }
												}
											);
											rom_directory_contents_current_y = (LoadROMDirectoryContents.size() % LoadROMMenu.selectable_elements_per_page) ? rom_directory_contents_current_y + 10 : 30;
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
									size_t load_rom_menu_page_count = LoadROMDirectoryContents.size() / LoadROMMenu.selectable_elements_per_page;
									if (LoadROMDirectoryContents.size() % LoadROMMenu.selectable_elements_per_page)
									{
										++load_rom_menu_page_count;
									}
									std::string LoadROMPageStatus;
									fmt::format_to(std::back_inserter(LoadROMPageStatus), "{}/{}", 1, load_rom_menu_page_count);
									LoadROMMenu.current_page = 0;
									GUI::Status& PageStatus = std::get<GUI::Status>(LoadROMMenu.static_element_list[1].element);
									PageStatus.status = std::move(LoadROMPageStatus);
									LoadROMMenu.selectable_element_list = std::move(LoadROMDirectoryContents);
									LoadROMMenu.current_selectable_menu_item = 0;
									app.DrawCurrentMenu();
									break;
								}
								case LoadROMMenuActivateEvent::LoadROMFile:
								{
									GUI::Menu& MainMenu = app.main_menu();
									GUI::File& SelectedROMFile = std::get<GUI::File>(LoadROMMenu.selectable_element_list[LoadROMMenu.current_selectable_menu_item].element);
									std::ifstream ROMFileStream(SelectedROMFile.text, std::ios::binary);
									std::unique_ptr<ROMData> NewROMData = std::make_unique<ROMData>();
									ROMFileStream.read(reinterpret_cast<char *>(NewROMData.get()), SelectedROMFile.size);
									MachineCore& machine = app.machine();
									machine.ROM(std::move(NewROMData));
									GUI::Status& CurrentROMStatus = std::get<GUI::Status>(MainMenu.static_element_list[3].element);
									CurrentROMStatus.status = SelectedROMFile.text;
									app.current_menu(MenuType::Main);
									app.DrawCurrentMenu();
									break;
								}
							}
							break;
						}
						case MenuType::MachineOptions:
						{
							MachineOptionsMenuActivateEvent activate_event = static_cast<MachineOptionsMenuActivateEvent>(MenuActivate(app.machine_options()));
							switch (activate_event)
							{
								case MachineOptionsMenuActivateEvent::ReturnToMainMenu:
								{
									app.current_menu(MenuType::Main);
									app.DrawCurrentMenu();
									break;
								}
							}
						}
						case MenuType::EmulatorOptions:
						{
							EmulatorOptionsMenuActivateEvent activate_event = static_cast<EmulatorOptionsMenuActivateEvent>(MenuActivate(app.emulator_options()));
							switch (activate_event)
							{
								case EmulatorOptionsMenuActivateEvent::ReturnToMainMenu:
								{
									app.current_menu(MenuType::Main);
									app.DrawCurrentMenu();
									break;
								}
							}
							break;
						}
					}
					break;
				}
				case SDL_SCANCODE_ESCAPE:
				{
					switch (app.current_menu())
					{
						case MenuType::Main:
						{
							app.exit();
							break;
						}
						case MenuType::LoadROM:
						{
							app.current_menu(MenuType::Main);
							app.DrawCurrentMenu();
							break;
						}
						case MenuType::MachineOptions:
						{
							app.current_menu(MenuType::Main);
							app.DrawCurrentMenu();
							break;
						}
						case MenuType::EmulatorOptions:
						{
							app.current_menu(MenuType::Main);
							app.DrawCurrentMenu();
							break;
						}
					}
					break;
				}
			}
		}
	};

	struct MenuKeyUp
	{
		void operator()(Application& app, SDL_Scancode scancode, uint16_t modifiers)
		{

		}
	};

	struct MachineKeyDown
	{
		void operator()(Application& app, SDL_Scancode scancode)
		{
			MachineCore& Machine = app.machine();
			switch (scancode)
			{
				case SDL_SCANCODE_RETURN:
				{
					bool run = Machine.run();
					Machine.run(run ? false : true);
					break;
				}
				case SDL_SCANCODE_ESCAPE:
				{
					RendererVariant& CurrentRenderer = app.current_renderer();
					switch (app.current_renderer_type())
					{
						case RendererType::OpenGL_21:
						{
							if constexpr (RendererSupport.OpenGL21)
							{
							}
							break;
						}
						case RendererType::OpenGL_33:
						{
							if constexpr (RendererSupport.OpenGL33)
							{
								std::unique_ptr<OpenGL::OpenGL33::Renderer> Renderer = std::move(std::get<std::unique_ptr<OpenGL::OpenGL33::Renderer>>(CurrentRenderer));
								SetDisplayType(*Renderer, DisplayType::Emulator);
								CurrentRenderer = std::move(Renderer);
							}
							break;
						}
					}
					app.operation_mode(OperationMode::Menu);
					break;
				}
				case SDL_SCANCODE_1:
				{
					if constexpr (KeypadCount == 1)
					{
						set_key_status(Machine, 0x1, true);
					}
					else
					{
						set_key_status(Machine, 0x0, 0x1, true);
					}
					break;
				}
				case SDL_SCANCODE_2:
				{
					if constexpr (KeypadCount == 1)
					{
						set_key_status(Machine, 0x2, true);
					}
					else
					{
						set_key_status(Machine, 0x0, 0x2, true);
					}
					break;
				}
				case SDL_SCANCODE_3:
				{
					if constexpr (KeypadCount == 1)
					{
						set_key_status(Machine, 0x3, true);
					}
					else
					{
						set_key_status(Machine, 0x0, 0x3, true);
					}
					break;
				}
				case SDL_SCANCODE_4:
				{
					if constexpr (KeypadCount == 1)
					{
						set_key_status(Machine, 0xC, true);
					}
					else
					{
						set_key_status(Machine, 0x0, 0xC, true);
					}
					break;
				}
				case SDL_SCANCODE_Q:
				{
					if constexpr (KeypadCount == 1)
					{
						set_key_status(Machine, 0x4, true);
					}
					else
					{
						set_key_status(Machine, 0x0, 0x4, true);
					}
					break;
				}
				case SDL_SCANCODE_W:
				{
					if constexpr (KeypadCount == 1)
					{
						set_key_status(Machine, 0x5, true);
					}
					else
					{
						set_key_status(Machine, 0x0, 0x5, true);
					}
					break;
				}
				case SDL_SCANCODE_E:
				{
					if constexpr (KeypadCount == 1)
					{
						set_key_status(Machine, 0x6, true);
					}
					else
					{
						set_key_status(Machine, 0x0, 0x6, true);
					}
					break;
				}
				case SDL_SCANCODE_R:
				{
					if constexpr (KeypadCount == 1)
					{
						set_key_status(Machine, 0xD, true);
					}
					else
					{
						set_key_status(Machine, 0x0, 0xD, true);
					}
					break;
				}
				case SDL_SCANCODE_A:
				{
					if constexpr (KeypadCount == 1)
					{
						set_key_status(Machine, 0x7, true);
					}
					else
					{
						set_key_status(Machine, 0x0, 0x7, true);
					}
					break;
				}
				case SDL_SCANCODE_S:
				{
					if constexpr (KeypadCount == 1)
					{
						set_key_status(Machine, 0x8, true);
					}
					else
					{
						set_key_status(Machine, 0x0, 0x8, true);
					}
					break;
				}
				case SDL_SCANCODE_D:
				{
					if constexpr (KeypadCount == 1)
					{
						set_key_status(Machine, 0x9, true);
					}
					else
					{
						set_key_status(Machine, 0x0, 0x9, true);
					}
					break;
				}
				case SDL_SCANCODE_F:
				{
					if constexpr (KeypadCount == 1)
					{
						set_key_status(Machine, 0xE, true);
					}
					else
					{
						set_key_status(Machine, 0x0, 0xE, true);
					}
					break;
				}
				case SDL_SCANCODE_Z:
				{
					if constexpr (KeypadCount == 1)
					{
						set_key_status(Machine, 0xA, true);
					}
					else
					{
						set_key_status(Machine, 0x0, 0xA, true);
					}
					break;
				}
				case SDL_SCANCODE_X:
				{
					if constexpr (KeypadCount == 1)
					{
						set_key_status(Machine, 0x0, true);
					}
					else
					{
						set_key_status(Machine, 0x0, 0x0, true);
					}
					break;
				}
				case SDL_SCANCODE_C:
				{
					if constexpr (KeypadCount == 1)
					{
						set_key_status(Machine, 0xB, true);
					}
					else
					{
						set_key_status(Machine, 0x0, 0xB, true);
					}
					break;
				}
				case SDL_SCANCODE_V:
				{
					if constexpr (KeypadCount == 1)
					{
						set_key_status(Machine, 0xF, true);
					}
					else
					{
						set_key_status(Machine, 0x0, 0xF, true);
					}
					break;
				}
			}
		}
	};

	struct MachineKeyUp
	{
		void operator()(Application& app, SDL_Scancode scancode)
		{
			MachineCore& Machine = app.machine();
			switch (scancode)
			{
				case SDL_SCANCODE_1:
				{
					if constexpr (KeypadCount == 1)
					{
						set_key_status(Machine, 0x1, false);
					}
					else
					{
						set_key_status(Machine, 0x0, 0x1, false);
					}
					break;
				}
				case SDL_SCANCODE_2:
				{
					if constexpr (KeypadCount == 1)
					{
						set_key_status(Machine, 0x2, false);
					}
					else
					{
						set_key_status(Machine, 0x0, 0x2, false);
					}
					break;
				}
				case SDL_SCANCODE_3:
				{
					if constexpr (KeypadCount == 1)
					{
						set_key_status(Machine, 0x3, false);
					}
					else
					{
						set_key_status(Machine, 0x0, 0x3, false);
					}
					break;
				}
				case SDL_SCANCODE_4:
				{
					if constexpr (KeypadCount == 1)
					{
						set_key_status(Machine, 0xC, false);
					}
					else
					{
						set_key_status(Machine, 0x0, 0xC, false);
					}
					break;
				}
				case SDL_SCANCODE_Q:
				{
					if constexpr (KeypadCount == 1)
					{
						set_key_status(Machine, 0x4, false);
					}
					else
					{
						set_key_status(Machine, 0x0, 0x4, false);
					}
					break;
				}
				case SDL_SCANCODE_W:
				{
					if constexpr (KeypadCount == 1)
					{
						set_key_status(Machine, 0x5, false);
					}
					else
					{
						set_key_status(Machine, 0x0, 0x5, false);
					}
					break;
				}
				case SDL_SCANCODE_E:
				{
					if constexpr (KeypadCount == 1)
					{
						set_key_status(Machine, 0x6, false);
					}
					else
					{
						set_key_status(Machine, 0x0, 0x6, false);
					}
					break;
				}
				case SDL_SCANCODE_R:
				{
					if constexpr (KeypadCount == 1)
					{
						set_key_status(Machine, 0xD, false);
					}
					else
					{
						set_key_status(Machine, 0x0, 0xD, false);
					}
					break;
				}
				case SDL_SCANCODE_A:
				{
					if constexpr (KeypadCount == 1)
					{
						set_key_status(Machine, 0x7, false);
					}
					else
					{
						set_key_status(Machine, 0x0, 0x7, false);
					}
					break;
				}
				case SDL_SCANCODE_S:
				{
					if constexpr (KeypadCount == 1)
					{
						set_key_status(Machine, 0x8, false);
					}
					else
					{
						set_key_status(Machine, 0x0, 0x8, false);
					}
					break;
				}
				case SDL_SCANCODE_D:
				{
					if constexpr (KeypadCount == 1)
					{
						set_key_status(Machine, 0x9, false);
					}
					else
					{
						set_key_status(Machine, 0x0, 0x9, false);
					}
					break;
				}
				case SDL_SCANCODE_F:
				{
					if constexpr (KeypadCount == 1)
					{
						set_key_status(Machine, 0xE, false);
					}
					else
					{
						set_key_status(Machine, 0x0, 0xE, false);
					}
					break;
				}
				case SDL_SCANCODE_Z:
				{
					if constexpr (KeypadCount == 1)
					{
						set_key_status(Machine, 0xA, false);
					}
					else
					{
						set_key_status(Machine, 0x0, 0xA, false);
					}
					break;
				}
				case SDL_SCANCODE_X:
				{
					if constexpr (KeypadCount == 1)
					{
						set_key_status(Machine, 0x0, false);
					}
					else
					{
						set_key_status(Machine, 0x0, 0x0, false);
					}
					break;
				}
				case SDL_SCANCODE_C:
				{
					if constexpr (KeypadCount == 1)
					{
						set_key_status(Machine, 0xB, false);
					}
					else
					{
						set_key_status(Machine, 0x0, 0xB, false);
					}
					break;
				}
				case SDL_SCANCODE_V:
				{
					if constexpr (KeypadCount == 1)
					{
						set_key_status(Machine, 0xF, false);
					}
					else
					{
						set_key_status(Machine, 0x0, 0xF, false);
					}
					break;
				}
			}
		}
	};
}