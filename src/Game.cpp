#include "Game.hpp"
#include "ResourcePath.hpp"
#include <cmath>
#include <algorithm>
#include <iostream>

Game::Game()
: window(sf::VideoMode({800, 600}), "Breakout"),
  paddle(400.f,560.f,120.f,20.f,700.f),
  ball(8.f),
  hudText(font, "", 20), 
  lives(3),
  score(0)
{
    window.setFramerateLimit(60);
    
    // load font for HUD (place a TTF at assets/Roboto-Regular.ttf)
    if(!font.openFromFile(resourcePath("Roboto-Regular.ttf"))) {
        std::cerr << "Failed to load font" << std::endl;
        exit(1);
    }

    hudText.setFont(font);
    hudText.setCharacterSize(20);
    hudText.setFillColor(sf::Color::White);

    createLevel();
    resetBall();
}

void Game::run() {
    while(window.isOpen()) {
        processEvents();

        float dt = clock.restart().asSeconds();

        if(dt > 0.05f) dt = 0.05f;

        update(dt);
        render();
    }
}

void Game::processEvents() {
    //sf::Event event;
    while(const std::optional event = window.pollEvent()) {
        if(event->is<sf::Event::Closed>()) window.close();
        if(event->is<sf::Event::KeyPressed>() && event->getIf<sf::Event::KeyPressed>()->code == sf::Keyboard::Key::Space) {
            if(ball.isStuck()) ball.launch();
        }
    }
}

void Game::update(float dt) {
    paddle.update(dt, window);

    if(ball.isStuck()) {
        // keep the ball sitting on the paddle until launch
        auto ppos = paddle.getPosition();
        ball.setPosition(ppos.x, ppos.y - (paddle.getBounds().size.y / 2.f + ball.getRadius() + 1.f));
    } else {
        ball.update(dt);
        handleCollisions();
    }

    // fell off bottom
    if(ball.getPosition().y - ball.getRadius() > window.getSize().y) {
        lives--;
        if(lives <= 0){
            // reset everything
            lives = 3;
            score = 0;
            createLevel();
        }
        resetBall();
    }
}

void Game::render() {
    window.clear(sf::Color(30,30,30));

    for(auto& b : bricks) b.draw(window);
    paddle.draw(window);
    ball.draw(window);

    hudText.setString("Score: " + std::to_string(score) + "  Lives: " + std::to_string(lives));
    hudText.setPosition({10.f, 10.f});
    if(font.getInfo().family != "") window.draw(hudText); 

    window.display();
}

void Game::resetBall() {
    auto ppos = paddle.getPosition();
    ball.reset(ppos.x, ppos.y - (paddle.getBounds().size.y / 2.f + ball.getRadius() + 1.f));
}

// circle vs axis-aligned rectangle collision. If collision, outNormal is set (points from rectangle -> circle center)
bool Game::circleRectCollision(Ball& ball, const sf::FloatRect& rect , sf::Vector2f& outNormal) {
    sf::Vector2f center = ball.getPosition();
    float radius = ball.getRadius();

    float nearestX = std::max(rect.position.x, std::min(center.x, rect.position.x + rect.size.x));
    float nearestY = std::max(rect.position.y, std::min(center.y, rect.position.y + rect.size.y));
    sf::Vector2f nearest{nearestX, nearestY};

    sf::Vector2f diff = center - nearest;
    float dist2 = diff.x * diff.x + diff.y * diff.y;

    if (dist2 <= radius * radius) {
        // If center exactly on nearest point (rare), pick normal by center-vs-rect-center
        if (dist2 == 0.f) {
          sf::Vector2f rectCenter{rect.position.x + rect.size.x / 2.f, rect.position.y + rect.size.y / 2.f};
          diff = center - rectCenter;
        }
    
        float len = std::sqrt(diff.x * diff.x + diff.y * diff.y);
        if (len == 0.f) outNormal = {0.f, -1.f};
        else outNormal = diff / len;
    
        return true;
      }
    return false;
}

void Game::handleCollisions() {
    // wall collisions
    sf::Vector2f vel = ball.getVelocity();
    float r = ball.getRadius();
    sf::Vector2f pos = ball.getPosition();
  
    if (pos.x - r < 0.f) {
      pos.x = r;
      vel.x = std::abs(vel.x);
      ball.setPosition(pos.x, pos.y);
      ball.setVelocity(vel);
    }
    if (pos.x + r > window.getSize().x) {
      pos.x = window.getSize().x - r;
      vel.x = -std::abs(vel.x);
      ball.setPosition(pos.x, pos.y);
      ball.setVelocity(vel);
    }
    if (pos.y - r < 0.f) {
      pos.y = r;
      vel.y = std::abs(vel.y);
      ball.setPosition(pos.x, pos.y);
      ball.setVelocity(vel);
    }
  
    // paddle
    sf::Vector2f normal;
    if (circleRectCollision(ball, paddle.getBounds(), normal)) {
      ball.reflect(normal);
  
      // nudge ball out to avoid re-collision
      sf::Vector2f center = ball.getPosition();
      sf::Vector2f newPos = center + normal * (ball.getRadius() + 0.1f);
      ball.setPosition(newPos.x, newPos.y);
  
      // add horizontal velocity based on hit position on paddle
      float offset = (ball.getPosition().x - paddle.getPosition().x) / (paddle.getBounds().size.x / 2.f); // in [-1,1]
      sf::Vector2f v = ball.getVelocity();
      v.x += offset * 150.f; // tweak factor for 'english'
      ball.setVelocity(v);
    }
  
    // bricks - handle at most one brick per frame to simplify
    for (auto& brick : bricks) {
      if (brick.destroyed()) continue;
      if (circleRectCollision(ball, brick.getBounds(), normal)) {
        brick.destroy();
        ball.reflect(normal);
        score += 100;
        sf::Vector2f center = ball.getPosition();
        sf::Vector2f newPos = center + normal * (ball.getRadius() + 0.1f);
        ball.setPosition(newPos.x, newPos.y);
        break;
      }
    }
  }
  
  void Game::createLevel() {
    bricks.clear();
    const int rows = 5;
    const int cols = 10;
    float bwidth = 60.f;
    float bheight = 20.f;
    float startX = (window.getSize().x - cols * bwidth) / 2.f + bwidth / 2.f;
    float startY = 50.f + bheight / 2.f;
  
    for (int r = 0; r < rows; ++r) {
      for (int c = 0; c < cols; ++c) {
        float x = startX + c * bwidth;
        float y = startY + r * (bheight + 6.f);
        sf::Color color(50 + r * 40, 100 + c * 10, 150);
        bricks.emplace_back(x, y, bwidth, bheight, color);
      }
    }
  }