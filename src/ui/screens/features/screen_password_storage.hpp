#pragma once
#include "PasswordGenerator.h"
#include "app/app_manager.hpp"
#include "features/screenmanager.hpp"
#include "ui/screens/screen_core.hpp"
#include "ui/themes/theme_core.hpp"
#include "ui/ui_configurations.hpp"
#include "ui/widgets/button.hpp"
#include "ui/widgets/rounded_rectangle.hpp"
#include "ui/widgets/text_box.hpp"
#include "utilities.h"
#include <SFML/Graphics.hpp>
#include <SFML/Window/Clipboard.hpp>
#include <algorithm>
#include <array>
#include <cctype>
#include <cmath>
#include <optional>
#include <string>
#include <vector>
inline sf::Color strengthLevelColor(Theme& thm, StrengthLevel level) {
  switch (level) {
  case StrengthLevel::WEAK:
    return thm.colorError;
  case StrengthLevel::FAIR:
    return thm.colorWarning;
  case StrengthLevel::GOOD:
    return thm.colorInfo;
  case StrengthLevel::STRONG:
    return thm.colorSuccess;
  case StrengthLevel::VERY_STRONG:
    return thm.colorSuccess;
  }
  return thm.colorTextMuted;
}
struct StoredPassword {
  std::string id, website, username, password, notes;
};
inline std::vector<StoredPassword>& storedPasswords() {
  static std::vector<StoredPassword> entries;
  return entries;
}
inline std::string truncate_text(const std::string& text, std::size_t max_chars) {
  if (text.size() <= max_chars)
    return text;
  return text.substr(0, max_chars) + "...";
}
class PasswordStorageScreen : public ScreenBase {
public:
  PasswordStorageScreen() {
    id = "password_storage";
  }
  std::vector<TextBox> text_boxes;
  bool is_password_visible_ = false;
  GeneratorOptions gen_options_;
  std::optional<PasswordStrengthResult> current_strength_;
  std::string last_evaluated_pwd_;
  bool show_strength_feedback_ = false;
  std::vector<bool> reveal_flags_;
  int page_ = 0;
  std::size_t per_page_ = 4;
  std::string status_message_;
  std::string last_search_query_;
  std::optional<std::string> editing_id_;
  bool needs_refresh_ = false;
  sf::RenderWindow* m_window = nullptr;
  void shaper(sf::RenderWindow* window) override {
    if (!window)
      return;
    m_window = window;
    if (app)
      thm = app->managerUi.current_theme;
    if (app && app->vault->isUnlocked() && storedPasswords().empty()) {
      std::vector<PasswordEntry> vaultEntries = app->vault->search("");
      for (const auto& e : vaultEntries) {
        StoredPassword sp;
        sp.id = e.id;
        sp.website = e.site;
        sp.username = e.username;
        sp.password = app->vault->getPassword(e.id).value_or("");
        sp.notes = e.notes;
        storedPasswords().push_back(sp);
      }
    }
    rrs.clear();
    buttons.clear();
    texts.clear();
    (void)fontB.openFromFile(Fonts::BOLD);
    (void)fontN.openFromFile(Fonts::MAIN_FONT);
    (void)fontM.openFromFile(Fonts::MONO);
    std::vector<StoredPassword>& entries = storedPasswords();
    if (reveal_flags_.size() != entries.size())
      reveal_flags_.resize(entries.size(), false);
    std::string search_query = text_boxes.size() > 4 ? text_boxes[4].getValue() : "";
    std::string search_lower = search_query;
    std::transform(search_lower.begin(), search_lower.end(), search_lower.begin(),
                   [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
    std::vector<std::size_t> filtered;
    for (std::size_t k = 0; k < entries.size(); ++k) {
      std::string uname = entries[k].website;
      std::transform(uname.begin(), uname.end(), uname.begin(),
                     [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
      if (search_lower.empty() || uname.find(search_lower) != std::string::npos)
        filtered.push_back(k);
    }
    std::size_t pages = filtered.empty() ? 1 : (filtered.size() + per_page_ - 1) / per_page_;
    const std::size_t filtered_count = filtered.size();
    if (page_ >= static_cast<int>(pages))
      page_ = static_cast<int>(pages) - 1;
    if (page_ < 0)
      page_ = 0;
    sf::Vector2f view = window->getView().getSize();
    float cx = view.x * 0.5f;
    float card_w = view.x - 60.f, card_left = 30.f, card_right = card_left + card_w;
    sf::Text back_txt(fontB, "Back", 18);
    back_txt.setFillColor(thm.colorText);
    Button back_btn({110.f, 40.f}, back_txt);
    back_btn.setFillColor(thm.colorPrimary, thm.colorPressed);
    back_btn.setPosition({85.f, 40.f});
    back_btn.onClick = [this]() { ScreenManager::instance().goBack(app); };
    buttons.push_back(back_btn);
    sf::Text title(fontB, "Password Storage", 30);
    title.setFillColor(thm.colorPrimary);
    sf::FloatRect title_bounds = title.getLocalBounds();
    title.setOrigin(
      {title_bounds.position.x + title_bounds.size.x * 0.5f, title_bounds.position.y + title_bounds.size.y * 0.5f});
    title.setPosition({cx, 40.f});
    texts.push_back(title);
    const float form_panel_h = 215.f, form_panel_cy = 192.5f;
    RoundedRectangleShape form_panel({card_w, form_panel_h}, 0.06f);
    form_panel.setPosition({cx, form_panel_cy});
    form_panel.setFillColor(thm.colorCard);
    rrs.push_back(form_panel);
    const float col_gap = 20.f, col0_x = card_left + 30.f, col0_w = 240.f;
    const float col1_x = col0_x + col0_w + col_gap, col1_w = 240.f;
    const float col2_x = col1_x + col1_w + col_gap, pwd_box_w = 190.f, toggle_btn_w = 65.f;
    const float col3_x = col2_x + pwd_box_w + 10.f + toggle_btn_w + col_gap;
    const float col3_w = std::max(180.f, card_right - 30.f - col3_x);
    const float label_y = 108.f, box_y = 132.f, box_h = 38.f;
    if (text_boxes.empty()) {
      for (std::size_t i = 0; i < 5; ++i)
        text_boxes.push_back(TextBox({col0_w, box_h}, i == 2 ? fontM : fontN));
    }
    text_boxes[0].setSize({col0_w, box_h});
    text_boxes[0].setPosition({col0_x, box_y});
    text_boxes[1].setSize({col1_w, box_h});
    text_boxes[1].setPosition({col1_x, box_y});
    text_boxes[2].setSize({pwd_box_w, box_h});
    text_boxes[2].setPosition({col2_x, box_y});
    text_boxes[2].setPassword(!is_password_visible_);
    text_boxes[3].setSize({col3_w, box_h});
    text_boxes[3].setPosition({col3_x, box_y});
    const std::array<std::pair<std::string, float>, 4> form_labels = {
      {{"Website", col0_x}, {"Username", col1_x}, {"Password", col2_x}, {"Notes", col3_x}}};
    for (const auto& fl : form_labels) {
      sf::Text label(fontN, fl.first, 14);
      label.setFillColor(thm.colorTextSecondary);
      label.setPosition({fl.second, label_y});
      texts.push_back(label);
    }
    const float toggle_center_x = col2_x + pwd_box_w + 10.f + toggle_btn_w * 0.6f;
    const float toggle_center_y = box_y + box_h * 0.3f;
    sf::Text toggle_txt(fontB, is_password_visible_ ? "Hide" : "Show", 13);
    toggle_txt.setFillColor(thm.colorText);
    Button toggle_btn({toggle_btn_w, box_h}, toggle_txt);
    toggle_btn.setFillColor(thm.colorPrimary, thm.colorPressed);
    toggle_btn.setPosition({toggle_center_x, toggle_center_y});
    toggle_btn.onClick = [this]() {
      is_password_visible_ = !is_password_visible_;
      if (text_boxes.size() > 2)
        text_boxes[2].setPassword(!is_password_visible_);
      needs_refresh_ = true;
    };
    buttons.push_back(toggle_btn);
    const float row2_cy = 240.f;
    if (!status_message_.empty()) {
      sf::Text status(fontN, truncate_text(status_message_, 45), 14);
      status.setFillColor(status_message_.find("Error") != std::string::npos ||
                              status_message_.find("required") != std::string::npos
                            ? thm.colorError
                            : thm.colorInfo);
      status.setPosition({col0_x, row2_cy - 10.f});
      texts.push_back(status);
    }
    sf::Text add_txt(fontB, editing_id_.has_value() ? "Update" : "Add", 17);
    add_txt.setFillColor(thm.colorText);
    Button add_btn({110.f, 38.f}, add_txt);
    add_btn.setFillColor(editing_id_.has_value() ? sf::Color(230, 126, 34) : sf::Color(33, 100, 76), thm.colorPressed);
    add_btn.setPosition({card_left + 450.f, row2_cy});
    add_btn.onClick = [this]() {
      std::string website = text_boxes.size() > 0 ? text_boxes[0].getValue() : "";
      std::string username = text_boxes.size() > 1 ? text_boxes[1].getValue() : "";
      std::string password = text_boxes.size() > 2 ? text_boxes[2].getValue() : "";
      std::string notes = text_boxes.size() > 3 ? text_boxes[3].getValue() : "";
      if (website.empty() || password.empty()) {
        status_message_ = "Website and Password are required.";
        needs_refresh_ = true;
        return;
      }
      if (app && app->vault->isUnlocked()) {
        if (editing_id_.has_value()) {
          if (app->vault->updateDetails(*editing_id_, website, username, password, notes)) {
            for (auto& e : storedPasswords()) {
              if (e.id == *editing_id_) {
                e.website = website;
                e.username = username;
                e.password = password;
                e.notes = notes;
              }
            }
            status_message_ = "Updated entry.";
          } else {
            status_message_ = "Update failed.";
          }
          editing_id_.reset();
        } else {
          std::string new_id = app->vault->addPassword(website, username, password, "", notes);
          StoredPassword entry;
          entry.id = new_id;
          entry.website = website;
          entry.username = username;
          entry.password = password;
          entry.notes = notes;
          storedPasswords().push_back(std::move(entry));
          std::size_t pages = (storedPasswords().size() + per_page_ - 1) / per_page_;
          page_ = static_cast<int>(pages) - 1;
          status_message_ = "Added entry.";
        }
      } else {
        status_message_ = "Vault is locked.";
      }
      if (text_boxes.size() > 0)
        text_boxes[0].clear();
      if (text_boxes.size() > 1)
        text_boxes[1].clear();
      if (text_boxes.size() > 2)
        text_boxes[2].clear();
      if (text_boxes.size() > 3)
        text_boxes[3].clear();
      current_strength_.reset();
      last_evaluated_pwd_.clear();
      needs_refresh_ = true;
    };
    buttons.push_back(add_btn);
    sf::Text gen_txt(fontB, "Generate", 16);
    gen_txt.setFillColor(thm.colorText);
    Button gen_btn({120.f, 38.f}, gen_txt);
    gen_btn.setFillColor(sf::Color(40, 111, 87), thm.colorPressed);
    gen_btn.setPosition({card_left + 575.f, row2_cy});
    gen_btn.onClick = [this]() {
      try {
        RandomPasswordGenerator generator(gen_options_);
        std::string pwd = generator.generate();
        if (text_boxes.size() > 2)
          text_boxes[2].setValue(pwd);
        current_strength_ = PasswordStrengthChecker::check(pwd);
        last_evaluated_pwd_ = pwd;
        status_message_ = "Generated strong password.";
      } catch (const std::exception& e) {
        status_message_ = std::string("Error: ") + e.what();
      }
      needs_refresh_ = true;
    };
    buttons.push_back(gen_btn);
    sf::Text str_txt(fontB, "Strength", 16);
    str_txt.setFillColor(thm.colorText);
    Button str_btn({110.f, 38.f}, str_txt);
    str_btn.setFillColor(sf::Color(53, 148, 116), thm.colorPressed);
    str_btn.setPosition({card_left + 700.f, row2_cy});
    str_btn.onClick = [this]() {
      std::string pwd = text_boxes.size() > 2 ? text_boxes[2].getValue() : "";
      if (pwd.empty()) {
        status_message_ = "Enter a password to check strength.";
      } else {
        current_strength_ = PasswordStrengthChecker::check(pwd);
        last_evaluated_pwd_ = pwd;
        show_strength_feedback_ = !show_strength_feedback_;
        if (show_strength_feedback_ && !current_strength_->feedback.empty())
          status_message_ = current_strength_->feedback[0];
        else
          status_message_ = "Score: " + std::to_string(current_strength_->score) + "/100 (" +
                            strengthLevelToString(current_strength_->level) + ")";
      }
      needs_refresh_ = true;
    };
    buttons.push_back(str_btn);
    const float list_top = 315.f, list_h = std::max(200.f, view.y - list_top - 25.f);
    RoundedRectangleShape list_panel({card_w, list_h}, 0.06f);
    list_panel.setPosition({cx, list_top + list_h * 0.5f});
    list_panel.setFillColor(thm.colorSurface);
    rrs.push_back(list_panel);
    sf::Text list_title(fontB, "Saved Passwords (" + std::to_string(filtered_count) + ")", 20);
    list_title.setFillColor(thm.colorText);
    list_title.setPosition({card_left + 30.f, list_top + 16.f});
    texts.push_back(list_title);
    text_boxes[4].setSize({280.f, 30.f});
    text_boxes[4].setPosition({card_right - 30.f - 280.f, list_top + 10.f});
    sf::Text search_txt(fontN, "Search", 15);
    search_txt.setFillColor(thm.colorTextSecondary);
    search_txt.setPosition({card_right - 30.f - 340.f, list_top + 16.f});
    texts.push_back(search_txt);
    if (entries.empty()) {
      sf::Text empty_txt(fontN, "No saved passwords yet. Add one above.", 18);
      empty_txt.setFillColor(thm.colorTextMuted);
      sf::FloatRect eb = empty_txt.getLocalBounds();
      empty_txt.setOrigin({eb.position.x + eb.size.x * 0.5f, eb.position.y + eb.size.y * 0.5f});
      empty_txt.setPosition({cx, list_top + list_h * 0.5f});
      texts.push_back(empty_txt);
    } else if (filtered.empty()) {
      sf::Text empty_txt(fontN, "No passwords match your search.", 18);
      empty_txt.setFillColor(thm.colorTextMuted);
      sf::FloatRect eb = empty_txt.getLocalBounds();
      empty_txt.setOrigin({eb.position.x + eb.size.x * 0.5f, eb.position.y + eb.size.y * 0.5f});
      empty_txt.setPosition({cx, list_top + list_h * 0.5f});
      texts.push_back(empty_txt);
    } else {
      const float card_inner_w = card_w - 40.f, card_h = 74.f, card_step = 82.f, first_center_y = list_top + 80.f;
      const std::size_t start = static_cast<std::size_t>(page_) * per_page_;
      const std::size_t end = std::min(start + per_page_, filtered.size());
      for (std::size_t r = start; r < end; ++r) {
        const std::size_t i = filtered[r];
        const StoredPassword& e = entries[i];
        float cy = first_center_y + static_cast<float>(r - start) * card_step;
        RoundedRectangleShape card({card_inner_w, card_h}, 0.08f);
        card.setPosition({cx, cy});
        card.setFillColor(thm.colorCard);
        rrs.push_back(card);
        sf::Text website(fontB, truncate_text(e.website.empty() ? "(no website)" : e.website, 26), 18);
        website.setFillColor(thm.colorText);
        website.setPosition({card_left + 45.f, cy - 24.f});
        texts.push_back(website);
        sf::Text username(fontN, "User: " + truncate_text(e.username.empty() ? "-" : e.username, 24), 14);
        username.setFillColor(thm.colorTextSecondary);
        username.setPosition({card_left + 45.f, cy + 4.f});
        texts.push_back(username);
        if (!e.notes.empty()) {
          sf::Text notes(fontN, "Note: " + truncate_text(e.notes, 30), 13);
          notes.setFillColor(thm.colorTextMuted);
          notes.setPosition({card_left + 380.f, cy - 24.f});
          texts.push_back(notes);
        }
        bool revealed = i < reveal_flags_.size() && reveal_flags_[i];
        std::string shown = revealed ? e.password : std::string(10, '*');
        sf::Text password(fontM, "Pass: " + truncate_text(shown, 28), 14);
        password.setFillColor(revealed ? thm.colorText : thm.colorTextMuted);
        password.setPosition({card_left + 380.f, cy + 4.f});
        texts.push_back(password);
        sf::Text show_txt(fontB, revealed ? "Hide" : "Show", 14);
        show_txt.setFillColor(thm.colorText);
        Button show_btn({80.f, 32.f}, show_txt);
        show_btn.setFillColor(thm.colorPrimary, thm.colorPressed);
        show_btn.setPosition({card_right - 355.f, cy});
        show_btn.onClick = [this, i]() {
          if (i < reveal_flags_.size())
            reveal_flags_[i] = !reveal_flags_[i];
          needs_refresh_ = true;
        };
        buttons.push_back(show_btn);
        sf::Text copy_txt(fontB, "Copy", 14);
        copy_txt.setFillColor(thm.colorText);
        Button copy_btn({80.f, 32.f}, copy_txt);
        copy_btn.setFillColor(thm.colorPrimary, thm.colorPressed);
        copy_btn.setPosition({card_right - 265.f, cy});
        copy_btn.onClick = [this, i]() {
          std::vector<StoredPassword>& entries_ref = storedPasswords();
          if (i < entries_ref.size()) {
            sf::Clipboard::setString(entries_ref[i].password);
            status_message_ = "Password copied to clipboard.";
          }
          needs_refresh_ = true;
        };
        buttons.push_back(copy_btn);
        sf::Text edit_txt(fontB, "Edit", 14);
        edit_txt.setFillColor(thm.colorText);
        Button edit_btn({80.f, 32.f}, edit_txt);
        edit_btn.setFillColor(thm.colorPrimary, thm.colorPressed);
        edit_btn.setPosition({card_right - 175.f, cy});
        edit_btn.onClick = [this, i]() {
          std::vector<StoredPassword>& entries_ref = storedPasswords();
          if (i < entries_ref.size()) {
            editing_id_ = entries_ref[i].id;
            if (text_boxes.size() > 0)
              text_boxes[0].setValue(entries_ref[i].website);
            if (text_boxes.size() > 1)
              text_boxes[1].setValue(entries_ref[i].username);
            if (text_boxes.size() > 2)
              text_boxes[2].setValue(entries_ref[i].password);
            if (text_boxes.size() > 3)
              text_boxes[3].setValue(entries_ref[i].notes);
            is_password_visible_ = true;
            text_boxes[2].setPassword(false);
            last_evaluated_pwd_.clear();
            status_message_ = "Editing entry. Click orange Update to save.";
          }
          needs_refresh_ = true;
        };
        buttons.push_back(edit_btn);
        sf::Text remove_txt(fontB, "Remove", 14);
        remove_txt.setFillColor(thm.colorText);
        Button remove_btn({95.f, 32.f}, remove_txt);
        remove_btn.setFillColor(sf::Color(140, 58, 52), sf::Color(90, 38, 34));
        remove_btn.setPosition({card_right - 75.f, cy});
        remove_btn.onClick = [this, i]() {
          std::vector<StoredPassword>& entries_ref = storedPasswords();
          if (i < entries_ref.size()) {
            const std::string& target_id = entries_ref[i].id;
            if (app && app->vault->isUnlocked() && !target_id.empty()) {
              app->vault->deletePassword(target_id);
            }
            entries_ref.erase(entries_ref.begin() + static_cast<std::ptrdiff_t>(i));
            if (reveal_flags_.size() > i)
              reveal_flags_.erase(reveal_flags_.begin() + static_cast<std::ptrdiff_t>(i));
          }
          status_message_ = "Removed entry.";
          needs_refresh_ = true;
        };
        buttons.push_back(remove_btn);
      }
      if (pages > 1) {
        const float page_y = list_top + list_h - 26.f;
        sf::Text prev_txt(fontB, "< Prev", 15);
        prev_txt.setFillColor(thm.colorText);
        Button prev_btn({100.f, 32.f}, prev_txt);
        prev_btn.setFillColor(thm.colorPrimary, thm.colorPressed);
        prev_btn.setPosition({cx - 130.f, page_y});
        prev_btn.onClick = [this]() {
          if (page_ > 0) {
            --page_;
            needs_refresh_ = true;
          }
        };
        buttons.push_back(prev_btn);
        sf::Text next_txt(fontB, "Next >", 15);
        next_txt.setFillColor(thm.colorText);
        Button next_btn({100.f, 32.f}, next_txt);
        next_btn.setFillColor(thm.colorPrimary, thm.colorPressed);
        next_btn.setPosition({cx + 130.f, page_y});
        next_btn.onClick = [this, filtered_count]() {
          std::size_t total_pages = (filtered_count + per_page_ - 1) / per_page_;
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
        page_txt.setPosition({cx, page_y});
        texts.push_back(page_txt);
      }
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
    for (auto& tb : text_boxes)
      window->draw(tb);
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
      for (auto& tb : text_boxes)
        tb.setFocused(false);
      for (auto& tb : text_boxes) {
        if (tb.getGlobalBounds().contains(pos)) {
          tb.setFocused(true);
          break;
        }
      }
      init_button_animation(buttons, pos);
    }
    for (auto& tb : text_boxes)
      tb.handleEvent(event);
  }
  void updater() override {
    update_button_animation(buttons, fps);
    std::string current_query = text_boxes.size() > 4 ? text_boxes[4].getValue() : "";
    if (current_query != last_search_query_) {
      last_search_query_ = current_query;
      needs_refresh_ = true;
    }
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