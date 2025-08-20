#include "Ball.hpp"
#include <cmath>

Ball::Ball(float radius) : velocity(0.f,0.f), stuck(true) {
    shape.setRadius(radius);
    shape.setOrigin({radius, radius});
    shape.setFillColor(sf::Color::White);
}

void Ball::setPosition(float x, float y) { shape.setPosition({x, y}); }
void Ball::draw(sf::RenderWindow& window) const { window.draw(shape); }
void Ball::update(float dt) {
    if(stuck) return;
    shape.move(velocity * dt);
}

void Ball::launch() {
    if(!stuck) return;
    velocity = { 200.f, -350.f};
    stuck = false;
}

void Ball::reset(float x, float y) {
    setPosition(x, y);
    velocity = { 0.f, 0.f };
    stuck = true;
}

sf::Vector2f Ball::getPosition() const { return shape.getPosition(); }
float Ball::getRadius() const { return shape.getRadius(); }
sf::FloatRect Ball::getBounds() const { return shape.getGlobalBounds(); }
void Ball::setVelocity(const sf::Vector2f& v) { velocity = v; }
sf::Vector2f Ball::getVelocity() const { return velocity; }

void Ball::reflect(const sf::Vector2f& normal) {
    // v' = v - 2 * (v.n) * n
    float dot = velocity.x * normal.x + velocity.y * normal.y;
    velocity -= 2.f * dot * normal;

    // Keep a minimum speed so ball doesn't get stuck slow
    float speed = std::sqrt(velocity.x * velocity.x + velocity.y * velocity.y);
    if(speed < 200.f) {
        float k = 200.f / (speed + 1e-6f);
        velocity *= k;
    }
}