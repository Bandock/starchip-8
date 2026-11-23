#pragma once

#include <cstdint>
#include <string>
#include <memory>
#include <expected>
#include <concepts>
#include <chrono>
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
							MenuUp(app.load_rom_menu());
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
							MenuDown(app.load_rom_menu());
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
							LoadROMMenuActivateEvent activate_event = static_cast<LoadROMMenuActivateEvent>(MenuActivate(app.load_rom_menu()));
							switch (activate_event)
							{
								case LoadROMMenuActivateEvent::ChangeDirectory:
								{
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