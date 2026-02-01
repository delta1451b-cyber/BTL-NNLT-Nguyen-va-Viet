#include "GamePlay.h"
#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <vector>
#include <algorithm>
#include <string>
#include <cmath>

struct HighScoreEntry {
    std::string name;
    int score;
};

bool compareScores(const HighScoreEntry& a, const HighScoreEntry& b) {
    return a.score > b.score;
}

void processHighScore(sf::RenderWindow& window, int newScore) {
    window.setView(window.getDefaultView());

    sf::Font font;
    if (!font.loadFromFile("assets/arial.ttf")) return;

    std::vector<HighScoreEntry> scores;
    std::string filename = "highscores.txt";

    std::ifstream readFile(filename);
    if (readFile.is_open()) {
        std::string n;
        int s;
        while (readFile >> n >> s) {
            scores.push_back({n, s});
        }
        readFile.close();
    }

    std::sort(scores.begin(), scores.end(), compareScores);
    
    if (scores.size() > 5) scores.resize(5);

    if (scores.size() < 5 || newScore > scores.back().score) {
        
        std::string inputName = "";
        
        sf::Text guideText("NEW HIGH SCORE!\nNhap ten (Khong dau cach):", font, 30);
        guideText.setPosition(200, 200);
        guideText.setFillColor(sf::Color::Yellow);

        sf::Text nameText("", font, 40);
        nameText.setPosition(250, 300);
        nameText.setFillColor(sf::Color::White);

        bool isTyping = true;
        while (isTyping && window.isOpen()) {
            sf::Event event;
            while (window.pollEvent(event)) {
                if (event.type == sf::Event::Closed) {
                    window.close();
                    return;
                }
                if (event.type == sf::Event::TextEntered) {
                    if (event.text.unicode == 13) {
                        if (!inputName.empty()) isTyping = false;
                    } else if (event.text.unicode == 8) {
                        if (!inputName.empty()) inputName.pop_back();
                    } else if (event.text.unicode < 128) {
                        if (inputName.length() < 10)
                            inputName += static_cast<char>(event.text.unicode);
                    }
                }
            }
            
            nameText.setString(inputName + "_");
            
            window.clear(sf::Color::Black);
            window.draw(guideText);
            window.draw(nameText);
            window.display();
        }

        scores.push_back({inputName, newScore});
        std::sort(scores.begin(), scores.end(), compareScores);
        if (scores.size() > 5) scores.resize(5);

        std::ofstream writeFile(filename);
        if (writeFile.is_open()) {
            for (const auto& entry : scores) {
                writeFile << entry.name << " " << entry.score << std::endl;
            }
            writeFile.close();
        }
    }
}

GamePlay::GamePlay(sf::RenderWindow& window, float speedMultiplier)
    : window(window), score(0), speedMultiplier(speedMultiplier),
      direction(20.f, 0.f), nextDirection(20.f, 0.f), isPaused(false) {
    
    if (!snakeTexture.loadFromFile("assets/sn.png") ||
        !foodTexture.loadFromFile("assets/food.png") ||
        !backgroundTexture.loadFromFile("assets/background.png")) {
        std::cerr << "Error loading images!" << std::endl;
        exit(1);
    }

    backgroundSprite.setTexture(backgroundTexture);
    auto windowSize = window.getSize();
    backgroundSprite.setScale(
        static_cast<float>(windowSize.x) / backgroundTexture.getSize().x,
        static_cast<float>(windowSize.y) / backgroundTexture.getSize().y
    );

    Segment head;
    head.position = sf::Vector2f(200.f, 200.f);
    head.sprite.setTexture(snakeTexture);
    head.sprite.setScale(0.15f, 0.15f);
    head.sprite.setPosition(head.position);
    snake.push_back(head);

    if (!font.loadFromFile("assets/arial.ttf")) {
        std::cerr << "Error loading font!" << std::endl;
        exit(1);
    }

    scoreText.setFont(font);
    scoreText.setCharacterSize(25);
    scoreText.setFillColor(sf::Color::White);
    scoreText.setPosition(10.f, 10.f);

    srand(static_cast<unsigned>(time(0)));
    
    currentGameSpeed = 100.f / speedMultiplier;
    
    createMultipleFoods();
}

bool GamePlay::isFoodOnSnake(const sf::Sprite& food) {
    sf::FloatRect foodBounds = food.getGlobalBounds();
    for (const auto& segment : snake) {
        if (foodBounds.intersects(segment.sprite.getGlobalBounds())) {
            return true;
        }
    }
    return false;
}

void GamePlay::createMultipleFoods() {
    int numFoods = foodCount;  // Use default 1.0x spawn rate

    for (int i = 0; i < numFoods; ++i) {
        sf::Sprite food;
        food.setTexture(foodTexture);
        food.setScale(0.05f, 0.05f);
        
        bool validPosition = false;
        int attempts = 0;
        while (!validPosition && attempts < 100) {
            food.setPosition(
                static_cast<float>((rand() % 40) * 20),
                static_cast<float>((rand() % 30) * 20)
            );
            
            validPosition = !isFoodOnSnake(food);
            attempts++;
        }
        
        if (validPosition) {
            foods.push_back(food);
        }
    }
}

void GamePlay::moveSnake() {
    for (size_t i = snake.size() - 1; i > 0; --i) {
        snake[i].position = snake[i - 1].position;
        snake[i].sprite.setPosition(snake[i].position);
    }

    snake[0].position += direction;
    snake[0].sprite.setPosition(snake[0].position);
}

void GamePlay::processEvents() {
    sf::Event event;
    while (window.pollEvent(event)) {
        if (event.type == sf::Event::Closed) {
            window.close();
        }
        if (event.type == sf::Event::KeyPressed) {
            if (event.key.code == sf::Keyboard::Space) {
                isPaused = !isPaused;
            }
            else if (event.key.code == sf::Keyboard::Up && direction.y == 0) {
                nextDirection = sf::Vector2f(0, -20.f);
            }
            else if (event.key.code == sf::Keyboard::Down && direction.y == 0) {
                nextDirection = sf::Vector2f(0, 20.f);
            }
            else if (event.key.code == sf::Keyboard::Left && direction.x == 0) {
                nextDirection = sf::Vector2f(-20.f, 0);
            }
            else if (event.key.code == sf::Keyboard::Right && direction.x == 0) {
                nextDirection = sf::Vector2f(20.f, 0);
            }
        }
    }
}

bool GamePlay::checkCollision() {
    if (snake[0].position.x < 0 || snake[0].position.x >= window.getSize().x ||
        snake[0].position.y < 0 || snake[0].position.y >= window.getSize().y) {
        return true;
    }

    for (size_t i = 1; i < snake.size(); ++i) {
        if (snake[0].position == snake[i].position) {
            return true;
        }
    }

    return false;
}

void GamePlay::update() {
    if (isPaused) return;

    // Prevent moving into body - check if next direction would collide
    sf::Vector2f newHeadPos = snake[0].position + nextDirection;
    bool wouldCollide = false;
    for (size_t i = 1; i < snake.size(); ++i) {
        if (newHeadPos == snake[i].position) {
            wouldCollide = true;
            break;
        }
    }
    
    if (!wouldCollide) {
        direction = nextDirection;
    }

    moveSnake();

    if (checkCollision()) {
        processHighScore(window, score);
        displayMessage("Game Over! Final Score: " + std::to_string(score));
        window.close();
        return;
    }

    for (auto it = foods.begin(); it != foods.end();) {
        if (snake[0].sprite.getGlobalBounds().intersects(it->getGlobalBounds())) {
            score++;
            eatenFoods++;
            scoreText.setString("Score: " + std::to_string(score));

            Segment newSegment;
            newSegment.position = snake.back().position;
            newSegment.sprite.setTexture(snakeTexture);
            newSegment.sprite.setScale(0.15f, 0.15f);
            newSegment.sprite.setPosition(newSegment.position);
            snake.push_back(newSegment);

            it = foods.erase(it);

            if (eatenFoods % 2 == 0) {
                foodCount++;
            }
        }
        else {
            ++it;
        }
    }

    if (foods.empty()) {
        createMultipleFoods();
    }
}

void GamePlay::displayMessage(const std::string& message) {
    sf::Text messageText;
    messageText.setFont(font);
    messageText.setCharacterSize(50);
    messageText.setFillColor(sf::Color::Red);
    messageText.setString(message);

    messageText.setPosition(
        window.getSize().x / 2.f - messageText.getGlobalBounds().width / 2.f,
        window.getSize().y / 2.f - messageText.getGlobalBounds().height / 2.f
    );

    window.clear();
    window.draw(backgroundSprite);
    window.draw(messageText);
    window.display();

    sf::sleep(sf::seconds(3));
}

void GamePlay::render() {
    window.clear();
    window.draw(backgroundSprite);

    for (const auto& segment : snake) {
        window.draw(segment.sprite);
    }
    for (const auto& food : foods) {
        window.draw(food);
    }
    window.draw(scoreText);
    window.display();
}

void GamePlay::startGame() {
    sf::Clock clock;
    
    while (window.isOpen()) {
        processEvents();

        if (clock.getElapsedTime().asMilliseconds() > currentGameSpeed) {
            update();
            clock.restart();
        }

        render();
    }
}