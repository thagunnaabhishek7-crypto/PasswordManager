#pragma once
#include <SFML/Graphics.hpp>
#include <string>
namespace Window {
const unsigned int WIDTH = 1200;
const unsigned int HEIGHT = 800;
const std::string TITLE = "Password Manager";
const unsigned int FPS = 60;
} // namespace Window
namespace Colors {
const sf::Color TEAL_BACKGROUND(15, 20, 24);        // #0F1418 Near-Black
const sf::Color TEAL_SURFACE(22, 35, 43);           // #16232B Dark Slate
const sf::Color TEAL_PANEL(30, 44, 55);             // #1E2C37 Raised Slate
const sf::Color TEAL_CARD(22, 35, 43);              // #16232B Dark Slate
const sf::Color TEAL_PRIMARY(31, 111, 120);         // #1F6F78 Teal
const sf::Color TEAL_PRESSED(46, 154, 166);         // #2E9AA6 Brighter Teal
const sf::Color TEAL_TEXT(234, 242, 241);           // #EAF2F1 Off-White
const sf::Color TEAL_TEXT_SECONDARY(143, 163, 166); // #8FA3A6 Muted Gray
const sf::Color TEAL_TEXT_MUTED(107, 127, 130);     // #6B7F82 Dim Gray
const sf::Color SUCCESS(76, 211, 165);              // #4CD3A5 Soft Green
const sf::Color WARNING(246, 189, 96);
const sf::Color ERROR(232, 99, 90); // #E8635A Coral
const sf::Color INFO(76, 201, 240);
} // namespace Colors
namespace Fonts {
const std::string MAIN_FONT = "assets/Fonts/Archivo-Medium.ttf";
const std::string BOLD = "assets/Fonts/SpaceGrotesk-Bold.ttf";
const std::string MONO = "assets/Fonts/IBMPlexMono-Regular.ttf";
} // namespace Fonts
