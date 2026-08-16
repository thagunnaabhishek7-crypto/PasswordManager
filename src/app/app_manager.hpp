#pragma once
#include "ui/ui_manager.hpp"
#include "utilities.h"
#include <SFML/Graphics.hpp>
#include <optional>
#include <string>
class AppManager {
public:
  sf::RenderWindow window;
  float fps;
  UiManager managerUi;
  std::unique_ptr<VaultManager> vault;
  void init(std::string title, sf::Vector2u size);
  void run();
  void handleEvent(std::optional<sf::Event> e);
};
