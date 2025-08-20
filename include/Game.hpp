#pragma once
#include <SFML/Graphics.hpp>
#include "Paddle.hpp"
#include "Ball.hpp"
#include "Brick.hpp"
#include <vector>

class Game {
    public:
        Game();
        void run();
    private:
        void processEvents();
        void update(float dt);
        void render();
        void resetBall();
        bool circleRectCollision(Ball& ball, const sf::FloatRect& rect, sf::Vector2f& outNormal);
        void handleCollisions();
        void createLevel();

    private:
        sf::RenderWindow window;
        Paddle paddle;
        Ball ball;
        std::vector<Brick> bricks;
        sf::Font font;
        sf::Text hudText;
        int lives;
        int score;
        sf::Clock clock;
};