#include "Brick.hpp"

Brick::Brick(float x, float y, float w, float h, const sf::Color& color) : destroyedFlag(false) {
    shape.setSize({w, h});
    shape.setOrigin({w / 2.f , h / 2.f});
    shape.setPosition({x, y});
    shape.setFillColor(color);
    shape.setOutlineThickness(2.f);
    shape.setOutlineColor(sf::Color::Black);
}

void Brick::draw(sf::RenderWindow& window) const {
    if(!destroyedFlag) window.draw(shape);
}

sf::FloatRect Brick::getBounds() const { return shape.getGlobalBounds(); }