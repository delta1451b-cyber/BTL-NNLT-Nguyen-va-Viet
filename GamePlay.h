#pragma once
#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <vector>
#include <string>

struct Segment {
    sf::Vector2f position;
    sf::Sprite sprite;
};

class GamePlay {
public:
    GamePlay(sf::RenderWindow& window, float speedMultiplier = 1.0f);
    void startGame();

private:
    sf::RenderWindow& window;
    int score;
    float speedMultiplier;
    float currentGameSpeed;
    int foodCount = 1;
    int eatenFoods = 0;
    bool isPaused;

    sf::Vector2f direction;
    sf::Vector2f nextDirection;

    sf::Texture snakeTexture;
    sf::Texture foodTexture;
    sf::Texture backgroundTexture;

    sf::Sprite backgroundSprite;
    sf::Font font;
    sf::Text scoreText;

    std::vector<Segment> snake;
    std::vector<sf::Sprite> foods;

    void createMultipleFoods();
    void moveSnake();
    void processEvents();
    bool checkCollision();
    bool isFoodOnSnake(const sf::Sprite& food);
    void update();
    void displayMessage(const std::string& message);
    void render();
};