#pragma once
#include "app/app_manager.hpp"
#include "features/screenmanager.hpp"
#include "ui/screens/screen_core.hpp"
#include "ui/themes/theme_core.hpp"
#include "ui/ui_configurations.hpp"
#include "ui/widgets/button.hpp"
#include "ui/widgets/rounded_rectangle.hpp"
#include <SFML/Graphics.hpp>
#include <functional>
#include <optional>
#include <string>
#include <vector>
class MenuScreen : public ScreenBase {
public:
  struct Option {
    std::string label;
    std::function<void(AppManager*)> action;
  };
  MenuScreen(std::string screen_id, std::string title_text, std::string subtitle_text, std::vector<Option> options,
             bool white_option_text = false)
      : title_text_(std::move(title_text)), subtitle_text_(std::move(subtitle_text)), options_(std::move(options)),
        white_option_text_(white_option_text) {
    id = std::move(screen_id);
  }
  void shaper(sf::RenderWindow* window) override {
    if (!window)
      return;
    if (app)
      thm = app->managerUi.current_theme;
    rrs.clear();
    buttons.clear();
    texts.clear();
    (void)fontB.openFromFile(Fonts::BOLD);
    (void)fontN.openFromFile(Fonts::MAIN_FONT);
    sf::Vector2f view_size = window->getView().getSize();
    sf::Vector2f center = {view_size.x * 0.5f, view_size.y * 0.5f};
    sf::Vector2f size_container = {520.f, 430.f};
    RoundedRectangleShape container(size_container, 0.1f);
    container.setPosition(center);
    container.setFillColor(thm.colorCard);
    rrs.push_back(container);
    sf::Text title(fontB, title_text_, 32);
    title.setFillColor(thm.colorPrimary);
    sf::FloatRect titleBounds = title.getLocalBounds();
    title.setOrigin(
      {titleBounds.position.x + titleBounds.size.x * 0.5f, titleBounds.position.y + titleBounds.size.y * 0.5f});
    title.setPosition({center.x, center.y - 175.f});
    texts.push_back(title);
    sf::Text subtitle(fontN, subtitle_text_, 18);
    subtitle.setFillColor(thm.colorTextSecondary);
    sf::FloatRect subtitleBounds = subtitle.getLocalBounds();
    subtitle.setOrigin({subtitleBounds.position.x + subtitleBounds.size.x * 0.5f,
                        subtitleBounds.position.y + subtitleBounds.size.y * 0.5f});
    subtitle.setPosition({center.x, center.y - 135.f});
    texts.push_back(subtitle);
    const float start_y = center.y - 75.f;
    const float step_y = 65.f;
    for (std::size_t i = 0; i < options_.size(); ++i) {
      sf::Text txt(fontN, options_[i].label, 18);
      txt.setFillColor(white_option_text_ ? sf::Color::White : thm.colorText);
      Button btn({380.f, 48.f}, txt);
      btn.setFillColor(thm.colorPrimary, thm.colorPressed);
      btn.setPosition({center.x, start_y + step_y * static_cast<float>(i)});
      btn.onClick = [this, i]() { options_[i].action(app); };
      buttons.push_back(btn);
    }
  }
  void drawer(sf::RenderWindow* window) override {
    if (!window)
      return;
    window->clear(thm.colorBackground);
    for (auto& r : rrs)
      window->draw(r);
    for (auto& tx : texts)
      window->draw(tx);
    for (auto& b : buttons)
      window->draw(b);
  }
  void eventInitiator(std::optional<sf::Event> event) override {
    if (!event)
      return;
    sf::RenderWindow* window = app ? &app->window : nullptr;
    if (!window)
      return;
    if (event->is<sf::Event::Resized>()) {
      auto* e = event->getIf<sf::Event::Resized>();
      sf::FloatRect visibleArea({0.f, 0.f}, {static_cast<float>(e->size.x), static_cast<float>(e->size.y)});
      window->setView(sf::View(visibleArea));
      shaper(window);
    }
    if (event->is<sf::Event::MouseButtonPressed>()) {
      auto* e = event->getIf<sf::Event::MouseButtonPressed>();
      sf::Vector2i mouse_pixel_pos = {e->position.x, e->position.y};
      sf::Vector2f pos = window->mapPixelToCoords(mouse_pixel_pos);
      init_button_animation(buttons, pos);
    }
  }
  void updater() override {
  }

private:
  std::string title_text_;
  std::string subtitle_text_;
  std::vector<Option> options_;
  bool white_option_text_ = false;
};
