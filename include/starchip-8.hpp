#pragma once

#include <cstdint>
#include <string>
#include <memory>
#include <expected>
#include <concepts>
#include <chrono>
#include <filesystem>
#include <SDL3/SDL_main.h>
#include <fmt/core.h>
#include "renderer_type.hpp"
#include "renderer_support.hpp"
#include "current_core.hpp"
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
		SDLInitializationFailed
	};
	
	enum class OperationMode
	{
		Menu, Input, Machine
	};

	enum class MenuType
	{
		Main, LoadROM, EmulatorOptions
	};

	enum class MainMenuActivateEvent : int16_t
	{
		EnterEmulatorOptions, EnterLoadROM, ExitEmulator
	};

	enum class LoadROMMenuActivateEvent : int16_t
	{
		ChangeDirectory, LoadROMFile
	};

	enum class PageChangeEvent : int16_t
	{
		LoadROMPageChange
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
	} const Version = { 0, 0, 1};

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

			inline void current_menu(MenuType menu)
			{
				current_menu_ = menu;
			}

			inline MenuType current_menu() const
			{
				return current_menu_;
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

			inline GUI::Menu &emulator_options()
			{
				return EmulatorOptionsMenu;
			}
		private:
			Application(GUI::Menu &&MainMenu, GUI::Menu &&LoadROMMenu, GUI::Menu &&EmulatorOptionsMenu);

			std::chrono::high_resolution_clock::time_point current_tp;
			uint64_t refresh_accumulator;
			Window MainWindow;
			GLContext MainContext;
			RendererType CurrentRendererType;
			RendererVariant CurrentRenderer;
			MachineCore Machine;
			OperationMode current_operation_mode;
			MenuType current_menu_;
			bool exit_;

			GUI::Menu MainMenu, LoadROMMenu, EmulatorOptionsMenu;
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
						case MenuType::EmulatorOptions:
						{
							GUI::Menu& EmulatorOptions = app.emulator_options();
							EmulatorOptionsMenuChangedEvent changed_event = static_cast<EmulatorOptionsMenuChangedEvent>(MenuLeft(EmulatorOptions));
							switch (changed_event)
							{
								case EmulatorOptionsMenuChangedEvent::RendererChanged:
								{
									GUI::Button& CommitChanges = std::get<GUI::Button>(EmulatorOptions.selectable_element_list[1].element);
									CommitChanges.disabled = false;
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
						case MenuType::EmulatorOptions:
						{
							GUI::Menu& EmulatorOptions = app.emulator_options();
							EmulatorOptionsMenuChangedEvent changed_event = static_cast<EmulatorOptionsMenuChangedEvent>(MenuRight(EmulatorOptions));
							switch (changed_event)
							{
								case EmulatorOptionsMenuChangedEvent::RendererChanged:
								{
									GUI::Button& CommitChanges = std::get<GUI::Button>(EmulatorOptions.selectable_element_list[1].element);
									CommitChanges.disabled = false;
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
								case MainMenuActivateEvent::EnterLoadROM:
								{
									app.current_menu(MenuType::LoadROM);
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
														GUI::File{ entry_path.filename().string(), 0, rom_directory_contents_current_y, GUI::ColorData{ 0x00, 0xC0, 0x00 }, GUI::ColorData{ 0xC0, 0x00, 0xC0 }, GUI::ColorData{ 0xC0, 0xC0, 0x00 }, file_size, -1, false }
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
							}
							break;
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
}