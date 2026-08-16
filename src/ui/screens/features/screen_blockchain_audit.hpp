#pragma once
#include "app/app_manager.hpp"
#include "features/screenmanager.hpp"
#include "ui/screens/screen_core.hpp"
#include "ui/themes/theme_core.hpp"
#include "ui/ui_configurations.hpp"
#include "ui/widgets/button.hpp"
#include "ui/widgets/rounded_rectangle.hpp"
#include "utilities.h"
#include <SFML/Graphics.hpp>
#include <algorithm>
#include <ctime>
#include <optional>
#include <string>
#include <vector>
inline std::string format_audit_timestamp(std::time_t t) {
  std::tm tm = {};
  localtime_r(&t, &tm);
  char buf[32];
  strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M", &tm);
  return std::string(buf);
}
inline std::string truncate_audit_text(const std::string& text, std::size_t max_chars) {
  if (text.size() <= max_chars)
    return text;
  return text.substr(0, max_chars) + "...";
}
inline Blockchain& auditBlockchain() {
  static Blockchain chain;
  return chain;
}
class BlockchainAuditScreen : public ScreenBase {
public:
  BlockchainAuditScreen() {
    id = "blockchain_audit";
  }
  int page_ = 0;
  std::size_t per_page_ = 8;
  bool last_verified_ = false, chain_valid_ = false;
  std::string status_message_;
  bool needs_refresh_ = false;
  sf::RenderWindow* m_window = nullptr;
  void shaper(sf::RenderWindow* window) override {
    if (!window)
      return;
    m_window = window;
    if (app)
      thm = app->managerUi.current_theme;
    rrs.clear();
    buttons.clear();
    texts.clear();
    (void)fontB.openFromFile(Fonts::BOLD);
    (void)fontN.openFromFile(Fonts::MAIN_FONT);
    (void)fontM.openFromFile(Fonts::MONO);
    const std::vector<Block>& chain =
      ((app && app->vault->isUnlocked()) ? app->vault->getBlockchain() : auditBlockchain()).getChain();
    std::size_t pages = chain.empty() ? 1 : (chain.size() + per_page_ - 1) / per_page_;
    if (page_ >= static_cast<int>(pages))
      page_ = static_cast<int>(pages) - 1;
    if (page_ < 0)
      page_ = 0;
    sf::Vector2f view = window->getView().getSize();
    float cx = view.x * 0.5f;
    float panel_left = 60.f, panel_w = view.x - 120.f, panel_right = panel_left + panel_w;
    sf::Text back_txt(fontB, "Back", 18);
    back_txt.setFillColor(thm.colorText);
    Button back_btn({110.f, 40.f}, back_txt);
    back_btn.setFillColor(thm.colorPrimary, thm.colorPressed);
    back_btn.setPosition({115.f, 40.f});
    back_btn.onClick = [this]() { ScreenManager::instance().goBack(app); };
    buttons.push_back(back_btn);
    sf::Text title(fontB, "Blockchain Audit Trail", 28);
    title.setFillColor(thm.colorPrimary);
    sf::FloatRect title_bounds = title.getLocalBounds();
    title.setOrigin(
      {title_bounds.position.x + title_bounds.size.x * 0.5f, title_bounds.position.y + title_bounds.size.y * 0.5f});
    title.setPosition({cx, 40.f});
    texts.push_back(title);
    const float status_panel_top = 80.f, status_panel_h = 130.f,
                status_panel_cy = status_panel_top + status_panel_h * 0.5f;
    RoundedRectangleShape status_panel({panel_w, status_panel_h}, 0.08f);
    status_panel.setPosition({cx, status_panel_cy});
    status_panel.setFillColor(thm.colorCard);
    rrs.push_back(status_panel);
    sf::Text status_title(fontB, "Chain Integrity", 20);
    status_title.setFillColor(thm.colorText);
    status_title.setPosition({panel_left + 30.f, status_panel_top + 15.f});
    texts.push_back(status_title);
    sf::Color status_color = thm.colorTextMuted;
    std::string status_text = "Chain integrity has not been verified yet.";
    if (last_verified_) {
      if (chain_valid_) {
        status_color = thm.colorSuccess;
        status_text = "Chain intact all " + std::to_string(chain.size()) + " blocks verified.";
      } else {
        status_color = thm.colorError;
        status_text = "TAMPERED! Chain integrity check failed.";
      }
    }
    sf::Text status(fontB, status_text, 17);
    status.setFillColor(status_color);
    status.setPosition({panel_left + 30.f, status_panel_top + 45.f});
    texts.push_back(status);
    sf::Text block_count(fontN, "Blocks: " + std::to_string(chain.size()), 16);
    block_count.setFillColor(thm.colorTextSecondary);
    block_count.setPosition({panel_left + 30.f, status_panel_top + 75.f});
    texts.push_back(block_count);
    sf::Text verify_txt(fontB, "Verify Chain", 18);
    verify_txt.setFillColor(thm.colorText);
    Button verify_btn({180.f, 42.f}, verify_txt);
    verify_btn.setFillColor(thm.colorPrimary, thm.colorPressed);
    verify_btn.setPosition({panel_right - 480.f, status_panel_top + 60.f});
    verify_btn.onClick = [this]() {
      if (app && app->vault->isUnlocked())
        chain_valid_ = app->vault->verifyAuditLog();
      else
        chain_valid_ = auditBlockchain().isChainValid();
      last_verified_ = true;
      needs_refresh_ = true;
    };
    buttons.push_back(verify_btn);
    const float table_top = status_panel_top + status_panel_h + 25.f;
    const float table_bottom = std::max(table_top + 450.f, view.y - 35.f);
    const float table_h = table_bottom - table_top, table_cy = table_top + table_h * 0.5f;
    RoundedRectangleShape table_panel({panel_w, table_h}, 0.06f);
    table_panel.setPosition({cx, table_cy});
    table_panel.setFillColor(thm.colorSurface);
    rrs.push_back(table_panel);
    sf::Text table_title(fontB, "Audit Log (" + std::to_string(chain.size()) + ")", 20);
    table_title.setFillColor(thm.colorText);
    table_title.setPosition({panel_left + 30.f, table_top + 20.f});
    texts.push_back(table_title);
    const std::vector<std::string> headers = {"#", "Timestamp", "Action", "Entry ID", "Hash (first 12)"};
    const std::vector<float> col_x = {panel_left + 30.f, panel_left + 110.f, panel_left + 310.f, panel_left + 520.f,
                                      panel_left + 680.f};
    const float header_y = table_top + 55.f;
    for (std::size_t i = 0; i < headers.size(); ++i) {
      sf::Text head(fontB, headers[i], 15);
      head.setFillColor(thm.colorTextMuted);
      head.setPosition({col_x[i], header_y});
      texts.push_back(head);
    }
    const std::size_t start = static_cast<std::size_t>(page_) * per_page_;
    const std::size_t end = std::min(start + per_page_, chain.size());
    const float first_row_y = table_top + 95.f, row_step = 46.f;
    if (chain.empty()) {
      sf::Text empty_txt(fontN, "No audit entries yet.", 18);
      empty_txt.setFillColor(thm.colorTextMuted);
      sf::FloatRect eb = empty_txt.getLocalBounds();
      empty_txt.setOrigin({eb.position.x + eb.size.x * 0.5f, eb.position.y + eb.size.y * 0.5f});
      empty_txt.setPosition({cx, table_cy});
      texts.push_back(empty_txt);
    }
    for (std::size_t i = start; i < end; ++i) {
      const Block& b = chain[i];
      float ry = first_row_y + static_cast<float>(i - start) * row_step;
      if ((i - start) % 2 == 0) {
        RoundedRectangleShape row_bg({panel_w - 40.f, 38.f}, 0.15f);
        row_bg.setPosition({cx, ry + 12.f});
        row_bg.setFillColor(thm.colorPanel);
        rrs.push_back(row_bg);
      }
      const BlockData& data = b.getData();
      std::string hash_preview = b.getHash().substr(0, 12);
      const std::vector<std::string> cells = {std::to_string(b.getIndex()), format_audit_timestamp(b.getTimestamp()),
                                              auditActionToString(data.action),
                                              data.entryId.empty() ? "-" : data.entryId, hash_preview};
      for (std::size_t c = 0; c < cells.size(); ++c) {
        sf::Text cell(c == 4 ? fontM : fontN, truncate_audit_text(cells[c], c == 2 ? 18 : 18), 15);
        cell.setFillColor(c == 2 ? thm.colorPrimary : thm.colorTextSecondary);
        cell.setPosition({col_x[c], ry});
        texts.push_back(cell);
      }
    }
    if (pages > 1) {
      const float pagination_y = table_bottom - 35.f;
      sf::Text prev_txt(fontB, "< Prev", 16);
      prev_txt.setFillColor(thm.colorText);
      Button prev_btn({110.f, 36.f}, prev_txt);
      prev_btn.setFillColor(thm.colorPrimary, thm.colorPressed);
      prev_btn.setPosition({cx - 130.f, pagination_y});
      prev_btn.onClick = [this]() {
        if (page_ > 0) {
          --page_;
          needs_refresh_ = true;
        }
      };
      buttons.push_back(prev_btn);
      sf::Text next_txt(fontB, "Next >", 16);
      next_txt.setFillColor(thm.colorText);
      Button next_btn({110.f, 36.f}, next_txt);
      next_btn.setFillColor(thm.colorPrimary, thm.colorPressed);
      next_btn.setPosition({cx + 130.f, pagination_y});
      next_btn.onClick = [this]() {
        const auto& ch =
          ((app && app->vault->isUnlocked()) ? app->vault->getBlockchain() : auditBlockchain()).getChain();
        std::size_t total_pages = (ch.size() + per_page_ - 1) / per_page_;
        if (page_ + 1 < static_cast<int>(total_pages)) {
          ++page_;
          needs_refresh_ = true;
        }
      };
      buttons.push_back(next_btn);
      sf::Text page_txt(fontN, std::to_string(page_ + 1) + " / " + std::to_string(pages), 15);
      page_txt.setFillColor(thm.colorTextMuted);
      sf::FloatRect pb = page_txt.getLocalBounds();
      page_txt.setOrigin({pb.position.x + pb.size.x * 0.5f, pb.position.y + pb.size.y * 0.5f});
      page_txt.setPosition({cx, pagination_y});
      texts.push_back(page_txt);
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
      init_button_animation(buttons, pos);
    }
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