#pragma once
#include <SFML/Graphics.hpp>

class Brick {
    public:
        Brick(float x, float y, float w, float h, const sf::Color& color);
        void draw(sf::RenderWindow& window) const;
        sf::FloatRect getBounds() const;
        bool destroyed() const { return destroyedFlag; }
        void destroy() { destroyedFlag = true; }

    private:
        sf::RectangleShape shape;
        bool destroyedFlag;
};