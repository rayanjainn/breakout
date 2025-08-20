#pragma once 
#include <SFML/Graphics.hpp>

class Paddle {
    public:
        Paddle(float x, float y, float w, float h, float speed = 700.f);
        void update(float dt, const sf::RenderWindow& window);
        void draw(sf::RenderWindow& window) const;
        sf::FloatRect getBounds() const;
        void setPosition(float x, float y);
        sf::Vector2f getPosition() const;
    
    private:
        sf::RectangleShape shape;
        float speed;
};

