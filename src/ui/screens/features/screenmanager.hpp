#pragma once
#include "app/app_manager.hpp"
#include "ui/screens/screen_core.hpp"
#include <functional>
#include <memory>
#include <string>
#include <unordered_map>
#include <vector>
class ScreenManager {
public:
  using ScreenFactory = std::function<std::unique_ptr<Screen>(AppManager*)>;
  static ScreenManager& instance();
  void registerScreen(const std::string& id, ScreenFactory factory);
  template <typename ScreenType> void registerScreenFactory(const std::string& id) {
    registerScreen(id, [](AppManager* app) {
      auto screen = std::make_unique<ScreenType>();
      screen->app = app;
      return screen;
    });
  }
  bool hasScreen(const std::string& id) const;
  std::unique_ptr<Screen> build(AppManager* app, const std::string& id) const;
  bool goTo(AppManager* app, const std::string& id);
  bool goBack(AppManager* app);
  bool goHome(AppManager* app);
  const std::string& currentScreenId() const;

private:
  ScreenManager() = default;
  ScreenManager(const ScreenManager&) = delete;
  ScreenManager& operator=(const ScreenManager&) = delete;
  std::vector<std::string> history_;
  std::unordered_map<std::string, ScreenFactory> factories_;
};
inline ScreenManager& ScreenManager::instance() {
  static ScreenManager manager;
  return manager;
}
inline void ScreenManager::registerScreen(const std::string& id, ScreenFactory factory) {
  factories_[id] = std::move(factory);
}
inline bool ScreenManager::hasScreen(const std::string& id) const {
  return factories_.find(id) != factories_.end();
}
inline std::unique_ptr<Screen> ScreenManager::build(AppManager* app, const std::string& id) const {
  auto it = factories_.find(id);
  if (it == factories_.end())
    return nullptr;
  return it->second(app);
}
inline bool ScreenManager::goTo(AppManager* app, const std::string& id) {
  if (!app)
    return false;
  std::unique_ptr<Screen> screen = build(app, id);
  if (!screen)
    return false;
  if (app->managerUi.current_screen) {
    const std::string& current = app->managerUi.current_screen->id;
    if (history_.empty() || history_.back() != current) {
      history_.push_back(current);
    }
  }
  history_.push_back(id);
  app->managerUi.setScreen(std::move(screen));
  return true;
}
inline bool ScreenManager::goBack(AppManager* app) {
  if (!app || history_.size() <= 1)
    return false;
  history_.pop_back();
  const std::string& previous = history_.back();
  std::unique_ptr<Screen> screen = build(app, previous);
  if (!screen)
    return false;
  app->managerUi.setScreen(std::move(screen));
  return true;
}
inline bool ScreenManager::goHome(AppManager* app) {
  if (!app || history_.empty())
    return false;
  std::unique_ptr<Screen> screen = build(app, history_.front());
  if (!screen)
    return false;
  history_.clear();
  history_.push_back(screen->id);
  app->managerUi.setScreen(std::move(screen));
  return true;
}
inline const std::string& ScreenManager::currentScreenId() const {
  static const std::string empty;
  return history_.empty() ? empty : history_.back();
}
void registerAllScreens();
