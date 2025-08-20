#pragma once
#include <SFML/Graphics.hpp>

class Ball {
    public:
        Ball(float radius = 8.f);
        void setPosition(float x, float y);
        void draw(sf::RenderWindow& window) const;
        void update(float dt);
        void launch();
        void reset(float x, float y);
        sf::Vector2f getPosition() const;
        float getRadius() const;
        sf::FloatRect getBounds() const;
        sf::Vector2f getVelocity() const;
        void setVelocity(const sf::Vector2f& v);
        void reflect(const sf::Vector2f& normal);
        bool isStuck() const { return stuck; }
        bool setStuck(bool s) { return stuck = s; }

    private:
        sf::CircleShape shape;
        sf::Vector2f velocity;
        bool stuck;
};