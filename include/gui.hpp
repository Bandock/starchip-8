#pragma once
#include <cstdint>
#include <string>
#include <vector>
#include <concepts>
#include <variant>
#include <ranges>
#include <fmt/core.h>

namespace StarCHIP8
{
	namespace GUI
	{
		enum class StaticElementType
		{
			Text, Status
		};

		enum class SelectableElementType
		{
			Button, Toggle, Input, MultiChoice, Value, Directory, File
		};

		struct alignas(4) ColorData
		{
			uint8_t red;
			uint8_t green;
			uint8_t blue;
		};

		template <typename T>
		concept HasText = requires(T obj)
		{
			{ obj.text } -> std::convertible_to<std::string>;
		};

		template <typename T>
		concept HasStatus = requires(T obj)
		{
			{ obj.status } -> std::convertible_to<std::string>;
		};

		template <typename T>
		concept HasXY = requires(T obj)
		{
			{ obj.x } -> std::convertible_to<int32_t>;
			{ obj.y } -> std::convertible_to<int32_t>;
		};

		template <typename T>
		concept HasColor = requires(T obj)
		{
			{ obj.color } -> std::convertible_to<ColorData>;
		};

		template <typename T>
		concept HasStatusColor = requires(T obj)
		{
			{ obj.status_color } -> std::convertible_to<ColorData>;
		};

		template <typename T>
		concept HasSelectColor = requires(T obj)
		{
			{ obj.select_color } -> std::convertible_to<ColorData>;
		};

		template <typename T>
		concept HasDisabledColor = requires(T obj)
		{
			{ obj.disabled_color } -> std::convertible_to<ColorData>;
		};

		template <typename T>
		concept HasToggleColor = requires(T obj)
		{
			{ obj.toggle_color } -> std::convertible_to<ColorData>;
		};

		template <typename T>
		concept HasChoiceColor = requires(T obj)
		{
			{ obj.choice_color } -> std::convertible_to<ColorData>;
		};

		template <typename T>
		concept HasValueColor = requires(T obj)
		{
			{ obj.value_color } -> std::convertible_to<ColorData>;
		};

		template <typename T>
		concept HasSizeColor = requires(T obj)
		{
			{ obj.size_color } -> std::convertible_to<ColorData>;
		};

		template <typename T>
		concept HasSelect = requires(T obj)
		{
			{ obj.select } -> std::convertible_to<bool>;
		};

		template <typename T>
		concept HasDisabled = requires(T obj)
		{
			{ obj.disabled } -> std::convertible_to<bool>;
		};

		template <typename T>
		concept HasToggle = requires(T obj)
		{
			{ obj.toggle } -> std::convertible_to<bool>;
		};

		template <typename T>
		concept HasCursorPos = requires(T obj)
		{
			{ obj.cursor_pos } -> std::convertible_to<uint16_t>;
		};

		template <typename T>
		concept HasCurrentChoice = requires(T obj)
		{
			{ obj.current_choice } -> std::convertible_to<size_t>;
		};

		template <typename T>
		concept HasChoiceList = requires(T obj)
		{
			{ obj.choice_list } -> std::convertible_to<std::vector<std::string>>;
		};

		template <typename T>
		concept HasSelectableElementsPerPage = requires(T obj)
		{
			{ obj.selectable_elements_per_page } -> std::convertible_to<uint16_t>;
		};

		template <typename T>
		concept HasCurrentSelectableMenuItem = requires(T obj)
		{
			{ obj.current_selectable_menu_item } -> std::convertible_to<size_t>;
		};

		template <typename T>
		concept HasCurrentPage = requires(T obj)
		{
			{ obj.current_page } -> std::convertible_to<size_t>;
		};

		template <typename T>
		concept HasValue = requires(T obj)
		{
			{ obj.value } -> std::convertible_to<int32_t>;
		};

		template <typename T>
		concept HasMinMax = requires(T obj)
		{
			{ obj.min } -> std::convertible_to<int32_t>;
			{ obj.max } -> std::convertible_to<int32_t>;
		};

		template <typename T>
		concept HasSize = requires(T obj)
		{
			{ obj.size } -> std::convertible_to<size_t>;
		};

		template <typename T>
		concept HasHidden = requires(T obj)
		{
			{ obj.hidden } -> std::convertible_to<bool>;
		};

		struct Text
		{
			std::string text;
			int32_t x;
			int32_t y;
			ColorData color;
			bool hidden;
		};

		struct Status
		{
			std::string text;
			std::string status;
			int32_t x;
			int32_t y;
			ColorData color, status_color;
			bool hidden;
		};

		struct Button
		{
			std::string text;
			int32_t x;
			int32_t y;
			ColorData color, select_color, disabled_color;
			int16_t activate_event;
			bool select;
			bool disabled;
			bool hidden;
		};

		struct Toggle
		{
			std::string text;
			int32_t x;
			int32_t y;
			ColorData color, select_color, toggle_color;
			int16_t changed_event;
			int16_t activate_event;
			bool select;
			bool toggle;
			bool hidden;
		};

		struct MultiChoice
		{
			std::string text;
			int32_t x;
			int32_t y;
			ColorData color, select_color, choice_color;
			size_t current_choice;
			std::vector<std::string> choice_list;
			int16_t changed_event;
			int16_t activate_event;
			bool select;
			bool hidden;
		};

		struct Value
		{
			std::string text;
			int32_t x;
			int32_t y;
			ColorData color, select_color, value_color;
			int32_t value;
			int32_t min;
			int32_t max;
			int32_t modifier;
			int16_t changed_event;
			bool select;
			bool hidden;
		};

		struct Directory
		{
			std::string text;
			int32_t x;
			int32_t y;
			ColorData color, select_color;
			int16_t activate_event;
			bool select;
		};

		struct File
		{
			std::string text;
			int32_t x;
			int32_t y;
			ColorData color, select_color, size_color;
			size_t size;
			int16_t activate_event;
			bool select;
		};

		struct StaticElementData
		{
			StaticElementType type;
			std::variant<Text, Status> element;
		};

		struct SelectableElementData
		{
			SelectableElementType type;
			std::variant<Button, Toggle, MultiChoice, Value, Directory, File> element;
		};

		template <typename T>
		concept HasStaticElementList = requires(T obj)
		{
			{ obj.static_element_list } -> std::convertible_to<std::vector<StaticElementData>>;
		};

		template <typename T>
		concept HasSelectableElementList = requires(T obj)
		{
			{ obj.selectable_element_list } -> std::convertible_to<std::vector<SelectableElementData>>;
		};

		struct Menu
		{
			int32_t x;
			int32_t y;
			uint16_t selectable_elements_per_page;
			std::vector<StaticElementData> static_element_list;
			std::vector<SelectableElementData> selectable_element_list;
			size_t current_selectable_menu_item;
			size_t current_page;
			int16_t page_change_event;
			bool hidden;
		};

		struct MenuUp
		{
			int16_t operator()(Menu &menu)
			{
				size_t selectable_element_count = menu.selectable_element_list.size();
				if (selectable_element_count > 0)
				{
					if (menu.current_selectable_menu_item >= selectable_element_count)
					{
						menu.current_selectable_menu_item = selectable_element_count - 1;
					}
					switch (menu.selectable_element_list[menu.current_selectable_menu_item].type)
					{
						case SelectableElementType::Button:
						{
							Button& element = std::get<Button>(menu.selectable_element_list[menu.current_selectable_menu_item].element);
							element.select = false;
							break;
						}
						case SelectableElementType::Toggle:
						{
							Toggle& element = std::get<Toggle>(menu.selectable_element_list[menu.current_selectable_menu_item].element);
							element.select = false;
							break;
						}
						case SelectableElementType::MultiChoice:
						{
							MultiChoice& element = std::get<MultiChoice>(menu.selectable_element_list[menu.current_selectable_menu_item].element);
							element.select = false;
							break;
						}
						case SelectableElementType::Value:
						{
							Value& element = std::get<Value>(menu.selectable_element_list[menu.current_selectable_menu_item].element);
							element.select = false;
							break;
						}
						case SelectableElementType::Directory:
						{
							Directory& element = std::get<Directory>(menu.selectable_element_list[menu.current_selectable_menu_item].element);
							element.select = false;
							break;
						}
						case SelectableElementType::File:
						{
							File& element = std::get<File>(menu.selectable_element_list[menu.current_selectable_menu_item].element);
							element.select = false;
							break;
						}
					}
					bool change = true;
					while (change)
					{
						menu.current_selectable_menu_item = (menu.current_selectable_menu_item == 0) ? selectable_element_count - 1 : menu.current_selectable_menu_item - 1;
						size_t previous_page = menu.current_page;
						menu.current_page = menu.current_selectable_menu_item / menu.selectable_elements_per_page;
						switch (menu.selectable_element_list[menu.current_selectable_menu_item].type)
						{
							case SelectableElementType::Button:
							{
								Button& element = std::get<Button>(menu.selectable_element_list[menu.current_selectable_menu_item].element);
								if (!element.disabled)
								{
									element.select = true;
									change = false;
								}
								break;
							}
							case SelectableElementType::Toggle:
							{
								Toggle& element = std::get<Toggle>(menu.selectable_element_list[menu.current_selectable_menu_item].element);
								element.select = true;
								change = false;
								break;
							}
							case SelectableElementType::MultiChoice:
							{
								MultiChoice& element = std::get<MultiChoice>(menu.selectable_element_list[menu.current_selectable_menu_item].element);
								element.select = true;
								change = false;
								break;
							}
							case SelectableElementType::Value:
							{
								Value& element = std::get<Value>(menu.selectable_element_list[menu.current_selectable_menu_item].element);
								element.select = true;
								change = false;
								break;
							}
							case SelectableElementType::Directory:
							{
								Directory& element = std::get<Directory>(menu.selectable_element_list[menu.current_selectable_menu_item].element);
								element.select = true;
								change = false;
								break;
							}
							case SelectableElementType::File:
							{
								File& element = std::get<File>(menu.selectable_element_list[menu.current_selectable_menu_item].element);
								element.select = true;
								change = false;
								break;
							}
						}
						if (menu.current_page != previous_page)
						{
							return menu.page_change_event;
						}
					}
				}
				return -1;
			}
		};

		struct MenuDown
		{
			int16_t operator()(Menu &menu)
			{
				size_t selectable_element_count = menu.selectable_element_list.size();
				if (selectable_element_count > 0)
				{
					if (menu.current_selectable_menu_item >= selectable_element_count)
					{
						menu.current_selectable_menu_item = selectable_element_count - 1;
					}
					switch (menu.selectable_element_list[menu.current_selectable_menu_item].type)
					{
						case SelectableElementType::Button:
						{
							Button& element = std::get<Button>(menu.selectable_element_list[menu.current_selectable_menu_item].element);
							element.select = false;
							break;
						}
						case SelectableElementType::Toggle:
						{
							Toggle& element = std::get<Toggle>(menu.selectable_element_list[menu.current_selectable_menu_item].element);
							element.select = false;
							break;
						}
						case SelectableElementType::MultiChoice:
						{
							MultiChoice& element = std::get<MultiChoice>(menu.selectable_element_list[menu.current_selectable_menu_item].element);
							element.select = false;
							break;
						}
						case SelectableElementType::Value:
						{
							Value& element = std::get<Value>(menu.selectable_element_list[menu.current_selectable_menu_item].element);
							element.select = false;
							break;
						}
						case SelectableElementType::Directory:
						{
							Directory& element = std::get<Directory>(menu.selectable_element_list[menu.current_selectable_menu_item].element);
							element.select = false;
							break;
						}
						case SelectableElementType::File:
						{
							File& element = std::get<File>(menu.selectable_element_list[menu.current_selectable_menu_item].element);
							element.select = false;
							break;
						}
					}
					bool change = true;
					while (change)
					{
						menu.current_selectable_menu_item = (menu.current_selectable_menu_item == selectable_element_count - 1) ? 0 : menu.current_selectable_menu_item + 1;
						size_t previous_page = menu.current_page;
						menu.current_page = menu.current_selectable_menu_item / menu.selectable_elements_per_page;
						switch (menu.selectable_element_list[menu.current_selectable_menu_item].type)
						{
							case SelectableElementType::Button:
							{
								Button& element = std::get<Button>(menu.selectable_element_list[menu.current_selectable_menu_item].element);
								if (!element.disabled)
								{
									element.select = true;
									change = false;
								}
								break;
							}
							case SelectableElementType::Toggle:
							{
								Toggle& element = std::get<Toggle>(menu.selectable_element_list[menu.current_selectable_menu_item].element);
								element.select = true;
								change = false;
								break;
							}
							case SelectableElementType::MultiChoice:
							{
								MultiChoice& element = std::get<MultiChoice>(menu.selectable_element_list[menu.current_selectable_menu_item].element);
								element.select = true;
								change = false;
								break;
							}
							case SelectableElementType::Value:
							{
								Value& element = std::get<Value>(menu.selectable_element_list[menu.current_selectable_menu_item].element);
								element.select = true;
								change = false;
								break;
							}
							case SelectableElementType::Directory:
							{
								Directory& element = std::get<Directory>(menu.selectable_element_list[menu.current_selectable_menu_item].element);
								element.select = true;
								change = false;
								break;
							}
							case SelectableElementType::File:
							{
								File& element = std::get<File>(menu.selectable_element_list[menu.current_selectable_menu_item].element);
								element.select = true;
								change = false;
								break;
							}
						}
						if (menu.current_page != previous_page)
						{
							return menu.page_change_event;
						}
					}
				}
				return -1;
			}
		};

		struct MenuLeft
		{
			int16_t operator()(Menu& menu)
			{
				size_t selectable_element_count = menu.selectable_element_list.size();
				if (menu.current_selectable_menu_item >= selectable_element_count)
				{
					menu.current_selectable_menu_item = selectable_element_count - 1;
				}
				switch (menu.selectable_element_list[menu.current_selectable_menu_item].type)
				{
					case SelectableElementType::Toggle:
					{
						Toggle& element = std::get<Toggle>(menu.selectable_element_list[menu.current_selectable_menu_item].element);
						element.toggle = (!element.toggle) ? true : false;
						return element.changed_event;
					}
					case SelectableElementType::MultiChoice:
					{
						MultiChoice& element = std::get<MultiChoice>(menu.selectable_element_list[menu.current_selectable_menu_item].element);
						size_t choice_count = element.choice_list.size();
						if (choice_count > 0)
						{
							if (element.current_choice >= choice_count)
							{
								element.current_choice = choice_count - 1;
							}
							size_t previous_choice = element.current_choice;
							element.current_choice = (element.current_choice == 0) ? choice_count - 1 : element.current_choice - 1;
							if (element.current_choice != previous_choice)
							{
								return element.changed_event;
							}
						}
						break;
					}
					case SelectableElementType::Value:
					{
						Value& element = std::get<Value>(menu.selectable_element_list[menu.current_selectable_menu_item].element);
						if (element.value > element.min)
						{
							element.value = std::clamp(element.value - element.modifier, element.min, element.max);
							return element.changed_event;
						}
						break;
					}
				}
				return -1;
			}
		};

		struct MenuRight
		{
			int16_t operator()(Menu& menu)
			{
				size_t selectable_element_count = menu.selectable_element_list.size();
				if (menu.current_selectable_menu_item >= selectable_element_count)
				{
					menu.current_selectable_menu_item = selectable_element_count - 1;
				}
				switch (menu.selectable_element_list[menu.current_selectable_menu_item].type)
				{
					case SelectableElementType::Toggle:
					{
						Toggle& element = std::get<Toggle>(menu.selectable_element_list[menu.current_selectable_menu_item].element);
						element.toggle = (!element.toggle) ? true : false;
						return element.changed_event;
					}
					case SelectableElementType::MultiChoice:
					{
						MultiChoice& element = std::get<MultiChoice>(menu.selectable_element_list[menu.current_selectable_menu_item].element);
						size_t choice_count = element.choice_list.size();
						if (choice_count > 0)
						{
							if (element.current_choice >= choice_count)
							{
								element.current_choice = choice_count - 1;
							}
							size_t previous_choice = element.current_choice;
							element.current_choice = (element.current_choice == choice_count - 1) ? 0 : element.current_choice + 1;
							if (element.current_choice != previous_choice)
							{
								return element.changed_event;
							}
						}
						break;
					}
					case SelectableElementType::Value:
					{
						Value& element = std::get<Value>(menu.selectable_element_list[menu.current_selectable_menu_item].element);
						if (element.value < element.max)
						{
							element.value = std::clamp(element.value + element.modifier, element.min, element.max);
							return element.changed_event;
						}
						break;
					}
				}
				return -1;
			}
		};

		struct MenuActivate
		{
			int16_t operator()(Menu& menu)
			{
				size_t selectable_element_count = menu.selectable_element_list.size();
				if (menu.current_selectable_menu_item >= selectable_element_count)
				{
					menu.current_selectable_menu_item = selectable_element_count - 1;
				}
				switch (menu.selectable_element_list[menu.current_selectable_menu_item].type)
				{
					case SelectableElementType::Button:
					{
						Button& element = std::get<Button>(menu.selectable_element_list[menu.current_selectable_menu_item].element);
						return element.activate_event;
					}
					case SelectableElementType::Toggle:
					{
						Toggle& element = std::get<Toggle>(menu.selectable_element_list[menu.current_selectable_menu_item].element);
						element.toggle = (!element.toggle) ? true : false;
						return element.activate_event;
					}
					case SelectableElementType::Directory:
					{
						Directory& element = std::get<Directory>(menu.selectable_element_list[menu.current_selectable_menu_item].element);
						return element.activate_event;
					}
					case SelectableElementType::File:
					{
						File& element = std::get<File>(menu.selectable_element_list[menu.current_selectable_menu_item].element);
						return element.activate_event;
					}
				}
				return -1;
			}
		};

		template <typename RendererType, typename ElementType, typename DrawTextFunctionType> requires HasText<ElementType> && HasXY<ElementType> && HasColor<ElementType>
		&& HasHidden<ElementType>
		void DrawElement(RendererType& renderer, ElementType& element)
		{
			if (!element.hidden)
			{
				DrawTextFunctionType DrawText;
				DrawText(renderer, element.text, element.x, element.y, element.color.red, element.color.green, element.color.blue);
			}
		}

		template <typename RendererType, typename ElementType, typename DrawTextFunctionType> requires HasText<ElementType> && HasStatus<ElementType> && HasXY<ElementType>
		&& HasColor<ElementType> && HasStatusColor<ElementType> && HasHidden<ElementType>
		void DrawElement(RendererType& renderer, ElementType& element)
		{
			if (!element.hidden)
			{
				DrawTextFunctionType DrawText;
				std::string text_data;
				fmt::format_to(std::back_inserter(text_data), "{}:", element.text);
				DrawText(renderer, text_data, element.x, element.y, element.color.red, element.color.green, element.color.blue);
				int32_t current_x = element.x + ((text_data.size() + 1) * 8);
				DrawText(renderer, element.status, current_x, element.y, element.status_color.red, element.status_color.green, element.status_color.blue);
			}
		}

		template <typename RendererType, typename ElementType, typename DrawTextFunctionType> requires HasText<ElementType> && HasXY<ElementType> && HasColor<ElementType>
		&& HasSelectColor<ElementType> && HasDisabledColor<ElementType> && HasSelect<ElementType> && HasDisabled<ElementType> && HasHidden<ElementType>
		void DrawElement(RendererType& renderer, ElementType& element)
		{
			if (!element.hidden)
			{
				DrawTextFunctionType DrawText;
				ColorData& current_color = !element.select ? (!element.disabled ? element.color : element.disabled_color) : element.select_color;
				DrawText(renderer, element.text, element.x, element.y, current_color.red, current_color.green, current_color.blue);
			}
		}

		template <typename RendererType, typename ElementType, typename DrawTextFunctionType> requires HasText<ElementType> && HasXY<ElementType> && HasColor<ElementType>
		&& HasSelectColor<ElementType> && HasToggleColor<ElementType> && HasSelect<ElementType> && HasToggle<ElementType> && HasHidden<ElementType>
		void DrawElement(RendererType& renderer, ElementType& element)
		{
			if (!element.hidden)
			{
				DrawTextFunctionType DrawText;
				ColorData& current_color = !element.select ? element.color : element.select_color;
				std::string text_data;
				fmt::format_to(std::back_inserter(text_data), "{}:", element.text);
				DrawText(renderer, text_data, element.x, element.y, current_color.red, current_color.green, current_color.blue);
				int32_t current_x = element.x + ((text_data.size() + 1) * 8);
				DrawText(renderer, element.toggle ? "On" : "Off", current_x, element.y, element.toggle_color.red, element.toggle_color.green, element.toggle_color.blue);
			}
		}

		template <typename RendererType, typename ElementType, typename DrawTextFunctionType> requires HasText<ElementType> && HasXY<ElementType> && HasColor<ElementType>
		&& HasSelectColor<ElementType> && HasChoiceColor<ElementType> && HasSelect<ElementType> && HasCurrentChoice<ElementType> && HasChoiceList<ElementType> && HasHidden<ElementType>
		void DrawElement(RendererType& renderer, ElementType& element)
		{
			if (!element.hidden)
			{
				DrawTextFunctionType DrawText;
				ColorData& current_color = !element.select ? element.color : element.select_color;
				std::string text_data;
				fmt::format_to(std::back_inserter(text_data), "{}:", element.text);
				DrawText(renderer, text_data, element.x, element.y, current_color.red, current_color.green, current_color.blue);
				if (element.current_choice < element.choice_list.size())
				{
					int32_t current_x = element.x + ((text_data.size() + 1) * 8);
					DrawText(renderer, element.choice_list[element.current_choice], current_x, element.y, element.choice_color.red, element.choice_color.green, element.choice_color.blue);
				}
			}
		}

		template <typename RendererType, typename ElementType, typename DrawTextFunctionType> requires HasText<ElementType> && HasXY<ElementType> && HasColor<ElementType>
		&& HasSelectColor<ElementType> && HasValueColor<ElementType> && HasSelect<ElementType> && HasValue<ElementType> && HasHidden<ElementType>
		void DrawElement(RendererType& renderer, ElementType& element)
		{
			if (!element.hidden)
			{
				DrawTextFunctionType DrawText;
				ColorData& current_color = !element.select ? element.color : element.select_color;
				std::string text_data;
				fmt::format_to(std::back_inserter(text_data), "{}:", element.text);
				DrawText(renderer, text_data, element.x, element.y, current_color.red, current_color.green, current_color.blue);
				int32_t current_x = element.x + ((text_data.size() + 1) * 8);
				text_data = "";
				fmt::format_to(std::back_inserter(text_data), "{}", element.value);
				DrawText(renderer, text_data, current_x, element.y, element.value_color.red, element.value_color.green, element.value_color.blue);
			}
		}

		template <typename RendererType, typename ElementType, typename DrawTextFunctionType> requires HasText<ElementType> && HasXY<ElementType> && HasColor<ElementType>
		&& HasSelectColor<ElementType> && HasSelect<ElementType>
		void DrawElement(RendererType& renderer, ElementType& element)
		{
			DrawTextFunctionType DrawText;
			ColorData& current_color = !element.select ? element.color : element.select_color;
			DrawText(renderer, element.text, element.x, element.y, current_color.red, current_color.green, current_color.blue);
		}

		template <typename RendererType, typename ElementType, typename DrawTextFunctionType> requires HasText<ElementType> && HasXY<ElementType> && HasColor<ElementType>
		&& HasSelectColor<ElementType> && HasSizeColor<ElementType> && HasSize<ElementType> && HasSelect<ElementType>
		void DrawElement(RendererType& renderer, ElementType& element)
		{
			DrawTextFunctionType DrawText;
			ColorData& current_color = !element.select ? element.color : element.select_color;
			DrawText(renderer, element.text, element.x, element.y, current_color.red, current_color.green, current_color.blue);
			std::string text_data;
			fmt::format_to(std::back_inserter(text_data), "({} Bytes)", element.size);
			int32_t current_x = element.x + ((element.text.size() + 1) * 8);
			DrawText(renderer, text_data, current_x, element.y, element.size_color.red, element.size_color.green, element.size_color.blue);
		}

		template <typename RendererType, typename ElementType, typename DrawTextFunctionType> requires HasXY<ElementType> && HasSelectableElementsPerPage<ElementType>
		&& HasStaticElementList<ElementType> && HasSelectableElementList<ElementType> && HasCurrentPage<ElementType>
		void DrawElement(RendererType& renderer, ElementType& element)
		{
			if (!element.hidden)
			{
				for (auto& i : element.static_element_list)
				{
					switch (i.type)
					{
						case StaticElementType::Text:
						{
							Text current_element = std::get<Text>(i.element);
							current_element.x += element.x;
							current_element.y += element.y;
							DrawElement<RendererType, Text, DrawTextFunctionType>(renderer, current_element);
							break;
						}
						case StaticElementType::Status:
						{
							Status current_element = std::get<Status>(i.element);
							current_element.x += element.x;
							current_element.y += element.y;
							DrawElement<RendererType, Status, DrawTextFunctionType>(renderer, current_element);
							break;
						}
					}
				}
				size_t selectable_element_count = element.selectable_elements_per_page;
				if (selectable_element_count * (element.current_page + 1) > element.selectable_element_list.size())
				{
					selectable_element_count = element.selectable_element_list.size() % element.selectable_elements_per_page;
				}
				for (auto& i : std::views::counted(element.selectable_element_list.begin() + (element.selectable_elements_per_page * element.current_page), selectable_element_count))
				{
					switch (i.type)
					{
						case SelectableElementType::Button:
						{
							Button current_element = std::get<Button>(i.element);
							current_element.x += element.x;
							current_element.y += element.y;
							DrawElement<RendererType, Button, DrawTextFunctionType>(renderer, current_element);
							break;
						}
						case SelectableElementType::Toggle:
						{
							Toggle current_element = std::get<Toggle>(i.element);
							current_element.x += element.x;
							current_element.y += element.y;
							DrawElement<RendererType, Toggle, DrawTextFunctionType>(renderer, current_element);
							break;
						}
						case SelectableElementType::MultiChoice:
						{
							MultiChoice current_element = std::get<MultiChoice>(i.element);
							current_element.x += element.x;
							current_element.y += element.y;
							DrawElement<RendererType, MultiChoice, DrawTextFunctionType>(renderer, current_element);
							break;
						}
						case SelectableElementType::Value:
						{
							Value current_element = std::get<Value>(i.element);
							current_element.x += element.x;
							current_element.y += element.y;
							DrawElement<RendererType, Value, DrawTextFunctionType>(renderer, current_element);
							break;
						}
						case SelectableElementType::Directory:
						{
							Directory current_element = std::get<Directory>(i.element);
							current_element.x += element.x;
							current_element.y += element.y;
							DrawElement<RendererType, Directory, DrawTextFunctionType>(renderer, current_element);
							break;
						}
						case SelectableElementType::File:
						{
							File current_element = std::get<File>(i.element);
							current_element.x += element.x;
							current_element.y += element.y;
							DrawElement<RendererType, File, DrawTextFunctionType>(renderer, current_element);
							break;
						}
					}
				}
			}
		}
	}
}