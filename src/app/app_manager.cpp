#include "app_manager.hpp"
#include "features/screenmanager.hpp"
#include "ui/screens/screen_login.hpp"
void AppManager::init(std::string title, sf::Vector2u size) {
  fps = 60;
  window = sf::RenderWindow(sf::VideoMode(size), title);
  window.setFramerateLimit(fps);
  managerUi = UiManager(&window, "assets/Fonts/Archivo-Medium.ttf");
  vault = std::make_unique<VaultManager>("data");
  registerAllScreens();
  ScreenManager::instance().goTo(this, "login");
}
void AppManager::handleEvent(std::optional<sf::Event> e) {
  if (managerUi.current_screen) {
    managerUi.current_screen->eventInitiator(e);
  }
}
void AppManager::run() {
  while (window.isOpen()) {
    while (std::optional event = window.pollEvent()) {
      if (event->is<sf::Event::Closed>()) {
        window.close();
      } else {
        handleEvent(event);
      }
    }
    if (managerUi.changed_screen) {
      managerUi.current_screen->shaper(&window);
      managerUi.changed_screen = false;
    }
    managerUi.current_screen->updater();
    window.clear(sf::Color::White);
    managerUi.current_screen->drawer(&window);
    window.display();
  }
}
