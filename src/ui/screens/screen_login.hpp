#pragma once
#include "app/app_manager.hpp"
#include "features/screenmanager.hpp"
#include "ui/screens/screen_core.hpp"
#include "ui/themes/theme_core.hpp"
#include "ui/ui_configurations.hpp"
#include "ui/widgets/button.hpp"
#include "ui/widgets/rounded_rectangle.hpp"
#include "ui/widgets/text_box.hpp"
#include <SFML/Graphics.hpp>
#include <algorithm>
#include <string>
#include <vector>
class LoginScreen : public ScreenBase {
private:
  sf::RenderWindow* m_window = nullptr;

public:
  LoginScreen() {
    id = "login";
  }
  Theme thm;
  AppManager* app = nullptr;
  std::vector<TextBox> text_fields;
  std::string error_message_;
  bool is_password_visible_ = false;
  bool needs_refresh_ = false;
  void shaper(sf::RenderWindow* window) override {
    if (!window)
      return;
    m_window = window;
    if (app)
      thm = app->managerUi.current_theme;
    std::string prev_user = text_fields.size() > 0 ? text_fields[0].getValue() : "";
    std::string prev_pass = text_fields.size() > 1 ? text_fields[1].getValue() : "";
    rrs.clear();
    buttons.clear();
    text_fields.clear();
    texts.clear();
    (void)fontB.openFromFile(Fonts::BOLD);
    (void)fontN.openFromFile(Fonts::MAIN_FONT);
    (void)fontM.openFromFile(Fonts::MONO);
    sf::Vector2f view_size = window->getView().getSize();
    sf::Vector2f center = {view_size.x * 0.5f, view_size.y * 0.5f};
    sf::Vector2f size_container = {450.f, 500.f};
    RoundedRectangleShape container(size_container, 0.1f);
    container.setPosition(center);
    container.setFillColor(thm.colorCard);
    rrs.push_back(container);
    sf::Text label(fontB, "Welcome to the Password Manager");
    label.setCharacterSize(28);
    sf::FloatRect labelBounds = label.getLocalBounds();
    label.setOrigin({labelBounds.size.x * 0.5f, labelBounds.size.y * 0.5f});
    label.setPosition({center.x, center.y - 300.f});
    label.setFillColor(thm.colorPrimary);
    texts.push_back(label);
    sf::Text title(fontB, "Signup / Login");
    title.setCharacterSize(28);
    sf::FloatRect titleBounds = title.getLocalBounds();
    title.setOrigin({titleBounds.size.x * 0.5f, titleBounds.size.y * 0.5f});
    title.setPosition({center.x, center.y - 176.f});
    title.setFillColor(thm.colorPrimary);
    texts.push_back(title);
    sf::Text text_username(fontN, "Username");
    text_username.setCharacterSize(18);
    text_username.setFillColor(thm.colorTextSecondary);
    text_username.setPosition({center.x - 150.f, center.y - 114.f});
    TextBox username({300.f, 40.f}, fontN);
    username.setPosition({center.x - 150.f, center.y - 84.f});
    if (!prev_user.empty())
      username.setValue(prev_user);
    texts.push_back(text_username);
    text_fields.push_back(username);
    sf::Text text_pass(fontN, "Password");
    text_pass.setCharacterSize(18);
    text_pass.setFillColor(thm.colorTextSecondary);
    text_pass.setPosition({center.x - 150.f, center.y - 5.f});
    TextBox password({228.f, 40.f}, fontM);
    password.setPosition({center.x - 150.f, center.y + 23.f});
    password.setPassword(!is_password_visible_);
    if (!prev_pass.empty())
      password.setValue(prev_pass);
    texts.push_back(text_pass);
    text_fields.push_back(password);
    sf::Text toggle_txt(fontB, is_password_visible_ ? "Hide" : "Show", 14);
    toggle_txt.setFillColor(thm.colorText);
    Button toggle_btn({64.f, 40.f}, toggle_txt);
    toggle_btn.setFillColor(thm.colorPrimary, thm.colorPressed);
    toggle_btn.setPosition({center.x + 118.f, center.y + 38.f});
    toggle_btn.onClick = [this]() {
      is_password_visible_ = !is_password_visible_;
      if (text_fields.size() > 1) {
        text_fields[1].setPassword(!is_password_visible_);
      }
      needs_refresh_ = true;
    };
    buttons.push_back(toggle_btn);
    sf::Text txt0(fontB, "Signup", 22);
    txt0.setFillColor(sf::Color::Black);
    Button regst({140.f, 40.f}, txt0);
    regst.setFillColor(thm.colorSuccess, thm.colorPressed);
    regst.setPosition({center.x - 80.f, center.y + 111.f});
    regst.onClick = [this]() {
      std::string username = text_fields[0].getValue();
      std::string password = text_fields[1].getValue();
      if (username.empty() || password.empty()) {
        error_message_ = "Enter both a username and a password.";
        needs_refresh_ = true;
        return;
      }
      error_message_.clear();
      if (app) {
        app->vault->createVault(password);
      }
      ScreenManager::instance().goTo(app, "main_menu");
    };
    buttons.push_back(regst);
    sf::Text txt(fontB, "Login", 22);
    txt.setFillColor(sf::Color::Black);
    Button login({140.f, 40.f}, txt);
    login.setFillColor(thm.colorSuccess, thm.colorPressed);
    login.setPosition({center.x + 80.f, center.y + 111.f});
    login.onClick = [this]() {
      std::string username = text_fields[0].getValue();
      std::string password = text_fields[1].getValue();
      if (username.empty() || password.empty()) {
        error_message_ = "Enter both a username and a password.";
        needs_refresh_ = true;
        return;
      }
      error_message_.clear();
      if (app) {
        if (!app->vault->unlock(password)) {
          error_message_ = "Invalid password or vault not found.";
          needs_refresh_ = true;
          return;
        }
      }
      ScreenManager::instance().goTo(app, "main_menu");
    };
    buttons.push_back(login);
    sf::Text exit_txt(fontB, "Exit", 18);
    exit_txt.setFillColor(thm.colorText);
    Button exit_btn({300.f, 40.f}, exit_txt);
    exit_btn.setFillColor(thm.colorPrimary, thm.colorPressed);
    exit_btn.setPosition({center.x, center.y + 176.f});
    exit_btn.onClick = [this]() {
      if (app)
        app->window.close();
    };
    buttons.push_back(exit_btn);
    if (!error_message_.empty()) {
      sf::Text error_txt(fontN, error_message_, 15);
      sf::FloatRect errorBounds = error_txt.getLocalBounds();
      error_txt.setOrigin(
        {errorBounds.position.x + errorBounds.size.x * 0.5f, errorBounds.position.y + errorBounds.size.y * 0.5f});
      error_txt.setPosition({center.x, center.y + 78.f});
      error_txt.setFillColor(thm.colorError);
      texts.push_back(error_txt);
    }
  }
  void drawer(sf::RenderWindow* window) override {
    window->clear(thm.colorBackground);
    for (auto& r : rrs)
      window->draw(r);
    for (auto& tb : text_fields)
      window->draw(tb);
    for (auto& tx : texts)
      window->draw(tx);
    for (auto& b : buttons)
      window->draw(b);
  }
  void eventInitiator(std::optional<sf::Event> event) override {
    if (!event || !m_window)
      return;
    if (event->is<sf::Event::Resized>()) {
      auto* e = event->getIf<sf::Event::Resized>();
      sf::FloatRect visibleArea({0.f, 0.f}, {static_cast<float>(e->size.x), static_cast<float>(e->size.y)});
      m_window->setView(sf::View(visibleArea));
      shaper(m_window);
    }
    if (event->is<sf::Event::MouseButtonPressed>()) {
      auto* e = event->getIf<sf::Event::MouseButtonPressed>();
      sf::Vector2i mouse_pixel_pos = {e->position.x, e->position.y};
      sf::Vector2f pos = m_window->mapPixelToCoords(mouse_pixel_pos);
      for (auto& tb : text_fields)
        tb.setFocused(false);
      for (auto& tb : text_fields) {
        if (tb.getGlobalBounds().contains(pos)) {
          tb.setFocused(true);
          break;
        }
      }
      init_button_animation(buttons, pos);
    }
    for (auto& tb : text_fields)
      tb.handleEvent(event);
  }
  void updater() override {
    update_button_animation(buttons, fps);
    bool any_animating = false;
    for (const auto& b : buttons) {
      if (b.animation.isAnimating) {
        any_animating = true;
        break;
      }
    }
    if (needs_refresh_ && !any_animating && m_window) {
      needs_refresh_ = false;
      shaper(m_window);
    }
  }
};
