#include "Paddle.hpp"

Paddle::Paddle(float x, float y, float w, float h, float speed) : speed(speed) {
    shape.setSize({w, h});
    shape.setOrigin({w / 2.f , h / 2.f});
    shape.setPosition({x, y});
    shape.setFillColor(sf::Color::White);
}

void Paddle::update(float dt, const sf::RenderWindow& window) {
    float dir = 0.f;
    if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left)) dir -= 1.f;
    if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right)) dir += 1.f;

    sf::Vector2f pos = shape.getPosition();
    pos.x += dir * speed * dt;

    float halfW = shape.getSize().x / 2.f;
    if(pos.x - halfW < 0.f) pos.x = halfW;
    if(pos.x + halfW > window.getSize().x) pos.x = window.getSize().x - halfW;

    shape.setPosition(pos);
}

void Paddle::draw(sf::RenderWindow& window) const {
    window.draw(shape);
}

sf::FloatRect Paddle::getBounds() const { return shape.getGlobalBounds(); }
void Paddle::setPosition(float x, float y) { shape.setPosition({x, y}); }
sf::Vector2f Paddle::getPosition() const { return shape.getPosition(); }