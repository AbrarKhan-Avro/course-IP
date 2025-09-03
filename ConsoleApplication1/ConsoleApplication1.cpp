#include <SFML/Graphics.hpp>
#include <cmath>
#include <vector>

int main() {
    sf::RenderWindow window(sf::VideoMode(800, 600), "Breakout");
    window.setFramerateLimit(60);

    // Paddle
    sf::RectangleShape paddle(sf::Vector2f(100.f, 20.f));
    paddle.setFillColor(sf::Color::Cyan);
    paddle.setPosition(350.f, 550.f);

    // Ball
    sf::CircleShape ball(10.f);
    ball.setFillColor(sf::Color::White);
    ball.setPosition(395.f, 300.f);

    sf::Vector2f ballVelocity(200.f, 200.f);

    // Bricks
    std::vector<sf::RectangleShape> bricks;
    int rows = 5, cols = 10;
    float brickWidth = 70.f, brickHeight = 20.f;
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            sf::RectangleShape brick(sf::Vector2f(brickWidth, brickHeight));
            brick.setFillColor(sf::Color::Green);
            brick.setPosition(50 + j * (brickWidth + 5), 50 + i * (brickHeight + 5));
            bricks.push_back(brick);
        }
    }

    // Lives
    int lives = 3;
    float lifeRadius = 10.f; // size of the red circle

    sf::Clock clock;

    while (window.isOpen()) {
        float dt = clock.restart().asSeconds();

        // Handle events
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();
        }

        // Paddle control
        float speed = 300.f;
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left)) {
            paddle.move(-speed * dt, 0.f);
        }
        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right)) {
            paddle.move(speed * dt, 0.f);
        }

        // Keep paddle inside the window
        if (paddle.getPosition().x < 0)
            paddle.setPosition(0, paddle.getPosition().y);
        if (paddle.getPosition().x + paddle.getSize().x > 800)
            paddle.setPosition(800 - paddle.getSize().x, paddle.getPosition().y);

        // Ball movement
        ball.move(ballVelocity * dt);

        // Bounce off left/right walls
        if (ball.getPosition().x < 0 || ball.getPosition().x + ball.getRadius() * 2 > 800) {
            ballVelocity.x = -ballVelocity.x;
        }

        // Bounce off top wall
        if (ball.getPosition().y < 0) {
            ballVelocity.y = -ballVelocity.y;
        }

        // Bounce off paddle
        if (ball.getGlobalBounds().intersects(paddle.getGlobalBounds())) {
            ball.setPosition(ball.getPosition().x, paddle.getPosition().y - ball.getRadius() * 2);

            float paddleCenter = paddle.getPosition().x + paddle.getSize().x / 2.f;
            float ballCenter = ball.getPosition().x + ball.getRadius();
            float distance = (ballCenter - paddleCenter) / (paddle.getSize().x / 2.f);

            float maxAngle = 75.f * 3.14159f / 180.f;
            float bounceAngle = distance * maxAngle;

            float speed = std::sqrt(ballVelocity.x * ballVelocity.x + ballVelocity.y * ballVelocity.y);

            ballVelocity.x = speed * std::sin(bounceAngle);
            ballVelocity.y = -speed * std::cos(bounceAngle);
        }

        // Brick collisions
        for (size_t i = 0; i < bricks.size(); i++) {
            if (ball.getGlobalBounds().intersects(bricks[i].getGlobalBounds())) {
                bricks.erase(bricks.begin() + i);
                ballVelocity.y = -ballVelocity.y;
                break;
            }
        }

        // Ball falls below screen
        if (ball.getPosition().y > 600) {
            lives--;
            if (lives > 0) {
                ball.setPosition(395.f, 300.f);
                ballVelocity = { 200.f, 200.f };
            }
            else {
                // Reset game
                lives = 3;
                bricks.clear();
                for (int i = 0; i < rows; i++) {
                    for (int j = 0; j < cols; j++) {
                        sf::RectangleShape brick(sf::Vector2f(brickWidth, brickHeight));
                        brick.setFillColor(sf::Color::Green);
                        brick.setPosition(50 + j * (brickWidth + 5), 50 + i * (brickHeight + 5));
                        bricks.push_back(brick);
                    }
                }
                ball.setPosition(395.f, 300.f);
                ballVelocity = { 200.f, 200.f };
            }
        }

        // Draw everything
        window.clear(sf::Color::Black);
        window.draw(paddle);
        window.draw(ball);
        for (auto& brick : bricks) window.draw(brick);

        // Draw lives as red circles
        for (int i = 0; i < lives; i++) {
            sf::CircleShape life(lifeRadius);
            life.setFillColor(sf::Color::Red);
            life.setPosition(10.f + i * (lifeRadius * 2 + 5), 10.f);
            window.draw(life);
        }

        window.display();
    }

    return 0;
}
