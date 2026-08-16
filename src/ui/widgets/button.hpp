#pragma once
#include "rounded_rectangle.hpp"
#include <SFML/Graphics.hpp>
#include <cmath>
#include <functional>
#include <vector>
class Button : public sf::Drawable, public sf::Transformable {
public:
  struct Shape {
    sf::Vector2f origin;
    RoundedRectangleShape upper;
    RoundedRectangleShape lower;
    float offset_lower = 10.f;
  };
  struct Animation {
    bool isAnimating = false;
    float elasped_time = 0.f;
    float total_time = 0.2f;
  };
  Shape shape;
  Animation animation;
  sf::Text txt;
  float padding = 5.0f;
  sf::Vector2f size;
  std::function<void()> onClick;
  Button(sf::Vector2f size, sf::Text txt, std::function<void()> on_click = nullptr)
      : txt(std::move(txt)), size(size), onClick(on_click) {
    shape.upper.setSize(size);
    shape.lower.setSize(size);
    shape.upper.setPosition({0.f, 0.f});
    shape.lower.setPosition({0.f, shape.offset_lower});
    sf::FloatRect b = this->txt.getLocalBounds();
    this->txt.setOrigin({std::round(b.position.x + b.size.x / 2.f), std::round(b.position.y + b.size.y / 2.f)});
    this->txt.setPosition({0.f, 0.f});
  }
  void draw(sf::RenderTarget& target, sf::RenderStates states) const override {
    states.transform *= getTransform();
    target.draw(shape.lower, states);
    target.draw(shape.upper, states);
    target.draw(txt, states);
  }
  void setFillColor(sf::Color upper, sf::Color lower) {
    shape.upper.setFillColor(upper);
    shape.lower.setFillColor(lower);
  }
  void changePosition(sf::Vector2f pos) {
    setPosition(pos);
  }
  void changeSize(sf::Vector2f size) {
    this->size = size;
    shape.upper.setSize(size);
    shape.lower.setSize(size);
    shape.upper.setPosition({0.f, 0.f});
    shape.lower.setPosition({0.f, shape.offset_lower});
  }
  void fitText() {
    sf::FloatRect bRect = txt.getLocalBounds();
    txt.setOrigin(
      {std::round(bRect.position.x + bRect.size.x / 2.f), std::round(bRect.position.y + bRect.size.y / 2.f)});
    float requiredX = bRect.size.x + 2.f * padding;
    float requiredY = bRect.size.y + 2.f * padding;
    if (requiredX > size.x)
      size.x = requiredX;
    if (requiredY > size.y)
      size.y = requiredY;
    shape.upper.setSize(size);
    shape.lower.setSize(size);
    shape.upper.setPosition({0.f, 0.f});
    shape.lower.setPosition({0.f, shape.offset_lower});
  }
  sf::FloatRect getLocalBounds() const {
    return {{-size.x / 2.f, -size.y / 2.f}, {size.x, size.y + shape.offset_lower}};
  }
  sf::FloatRect getGlobalBounds() const {
    return getTransform().transformRect(getLocalBounds());
  }
  void setAnimationTime(float seconds) {
    animation.total_time = seconds;
  }
};
inline void init_button_animation(std::vector<Button>& buttons, sf::Vector2f pos_mouse) {
  for (Button& b : buttons) {
    if (b.getGlobalBounds().contains(pos_mouse) && !b.animation.isAnimating) {
      b.animation.isAnimating = true;
      b.animation.elasped_time = 0.f;
      b.onClick();
    }
  }
}
inline void update_button_animation(std::vector<Button>& buttons, float fps) {
  for (Button& b : buttons) {
    if (!b.animation.isAnimating)
      continue;
    float prct = (b.animation.total_time - b.animation.elasped_time) / b.animation.total_time;
    float offset = 0.f;
    if (prct < 0.5f) {
      offset = 2.f * prct * b.shape.offset_lower;
    } else if (prct < 1.0f) {
      offset = 2.f * (1.f - prct) * b.shape.offset_lower;
    }
    b.shape.upper.setPosition({0.f, offset});
    b.txt.setPosition({0.f, offset});
    b.animation.elasped_time += 1.f / fps;
    if (b.animation.elasped_time >= b.animation.total_time) {
      b.animation.isAnimating = false;
      b.animation.elasped_time = 0.f;
      b.shape.upper.setPosition({0.f, 0.f});
      b.txt.setPosition({0.f, 0.f});
    }
  }
}
