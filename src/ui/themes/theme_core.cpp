#include "theme_core.hpp"
#include "../ui_configurations.hpp"
Theme Theme::darkTeal() {
  Theme theme;
  theme.colorPrimary = Colors::TEAL_PRIMARY;
  theme.colorPressed = Colors::TEAL_PRESSED;
  theme.colorSurface = Colors::TEAL_SURFACE;
  theme.colorPanel = Colors::TEAL_PANEL;
  theme.colorCard = Colors::TEAL_CARD;
  theme.colorText = Colors::TEAL_TEXT;
  theme.colorTextSecondary = Colors::TEAL_TEXT_SECONDARY;
  theme.colorTextMuted = Colors::TEAL_TEXT_MUTED;
  theme.colorBackground = Colors::TEAL_BACKGROUND;
  theme.colorSuccess = Colors::SUCCESS;
  theme.colorWarning = Colors::WARNING;
  theme.colorError = Colors::ERROR;
  theme.colorInfo = Colors::INFO;
  return theme;
}
