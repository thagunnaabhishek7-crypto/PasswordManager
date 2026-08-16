#pragma once
#include <SFML/Graphics/Color.hpp>
class Theme {
public:
  sf::Color colorPrimary;
  sf::Color colorPressed;
  sf::Color colorSurface;
  sf::Color colorPanel;
  sf::Color colorCard;
  sf::Color colorText;
  sf::Color colorTextSecondary;
  sf::Color colorTextMuted;
  sf::Color colorBackground;
  sf::Color colorSuccess;
  sf::Color colorWarning;
  sf::Color colorError;
  sf::Color colorInfo;
  static Theme darkTeal();
};
