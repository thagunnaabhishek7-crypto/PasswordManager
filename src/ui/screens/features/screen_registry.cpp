#include "features/screen_blockchain_audit.hpp"
#include "features/screen_password_storage.hpp"
#include "features/screenmanager.hpp"
#include "ui/screens/screen_login.hpp"
#include "ui/screens/screen_menu.hpp"
#include <memory>
void registerAllScreens() {
  auto& manager = ScreenManager::instance();
  manager.registerScreenFactory<LoginScreen>("login");
  manager.registerScreen("main_menu", [](AppManager* app) {
    auto screen = std::make_unique<MenuScreen>(
      "main_menu", "Main Menu", "Choose an option",
      std::vector<MenuScreen::Option>{
        {"Password Storage", [](AppManager* a) { ScreenManager::instance().goTo(a, "password_storage"); }},
        {"Blockchain Status", [](AppManager* a) { ScreenManager::instance().goTo(a, "blockchain_audit"); }},
        {"Logout", [](AppManager* a) {
           if (a && a->vault)
             a->vault->lock();
           ScreenManager::instance().goTo(a, "login");
         }}});
    screen->app = app;
    return screen;
  });
  manager.registerScreenFactory<PasswordStorageScreen>("password_storage");
  manager.registerScreenFactory<BlockchainAuditScreen>("blockchain_audit");
}
