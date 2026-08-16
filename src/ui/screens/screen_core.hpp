#pragma once
#include "ui/themes/theme_core.hpp"
#include "ui/widgets/button.hpp"
#include "ui/widgets/rounded_rectangle.hpp"
#include <SFML/Graphics.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <functional>
#include <optional>
#include <string>
#include <vector>
class AppManager;
class Screen {
public:
  std::string id = "";
  virtual ~Screen() = default;
  virtual void shaper(sf::RenderWindow* window) = 0;
  virtual void drawer(sf::RenderWindow* window) = 0;
  virtual void eventInitiator(std::optional<sf::Event> event) = 0;
  virtual void updater() = 0;
};
class ScreenBase : public Screen {
public:
  AppManager* app = nullptr;

protected:
  Theme thm;
  std::vector<RoundedRectangleShape> rrs;
  std::vector<Button> buttons;
  std::vector<sf::Text> texts;
  sf::Font fontB;
  sf::Font fontN;
  sf::Font fontM;
  float fps = 60.f;
};
