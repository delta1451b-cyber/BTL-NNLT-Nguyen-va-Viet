#include "Menu.h"
#include <SFML/Graphics.hpp>
#include <iostream>
#include <fstream> 
#include <string>
#include <cmath>

Menu::Menu(sf::RenderWindow& window)
    : window(window), playSelected(false), exitSelected(false), isScoreVisible(false),
      settingsMenuVisible(false), speedMultiplier(1.0f), settingsInputString("1") {
    
    // Load images
    if (!backgroundTexture.loadFromFile("assets/menu.png") ||
        !playButtonTexture.loadFromFile("assets/button_play.png") ||
        !exitButtonTexture.loadFromFile("assets/exit.png") ||
        !titleTexture.loadFromFile("assets/title_highscore.png")) {
        std::cout << "LOI: Khong tim thay file anh trong assets!" << std::endl;
    }

    backgroundSprite.setTexture(backgroundTexture);

    sf::Vector2u windowSize = window.getSize();

    // Play Button
    playButtonSprite.setTexture(playButtonTexture);
    playButtonSprite.setOrigin(playButtonSprite.getGlobalBounds().width / 2, playButtonSprite.getGlobalBounds().height / 2);
    playButtonSprite.setPosition(windowSize.x * 0.5f, windowSize.y * 0.9f);

    // Exit Button
    exitButtonSprite.setTexture(exitButtonTexture);
    exitButtonSprite.setOrigin(exitButtonSprite.getGlobalBounds().width / 2, exitButtonSprite.getGlobalBounds().height / 2);
    exitButtonSprite.setPosition(windowSize.x * 0.8f, windowSize.y * 0.9f);

    // Settings Button (Black Square)
    settingsButton.setSize(sf::Vector2f(50.f, 50.f));
    settingsButton.setFillColor(sf::Color::Black);
    settingsButton.setOutlineThickness(2.f);
    settingsButton.setOutlineColor(sf::Color::White);
    settingsButton.setPosition(windowSize.x - 70.f, windowSize.y - 70.f);


    // Title
    titleSprite.setTexture(titleTexture);
    sf::FloatRect titleRect = titleSprite.getLocalBounds();
    titleSprite.setOrigin(titleRect.width / 2.0f, titleRect.height / 2.0f);
    titleSprite.setPosition(windowSize.x / 2.0f, 60);

    // Load Font
    if (!font.loadFromFile("assets/arial.ttf")) std::cout << "Loi font!" << std::endl;

    // Settings Background
    settingsBackground.setSize(sf::Vector2f(400, 220));
    settingsBackground.setFillColor(sf::Color(0, 0, 0, 230));
    settingsBackground.setOutlineThickness(2);
    settingsBackground.setOutlineColor(sf::Color::White);
    settingsBackground.setPosition(windowSize.x / 2.f - 200.f, windowSize.y / 2.f - 110.f);

    settingsTitle.setFont(font);
    settingsTitle.setString("Game Settings");
    settingsTitle.setCharacterSize(30);
    settingsTitle.setFillColor(sf::Color::Yellow);
    settingsTitle.setPosition(windowSize.x / 2.f - 100.f, windowSize.y / 2.f - 90.f);

    // Speed Multiplier Label
    speedLabel.setFont(font);
    speedLabel.setString("Speed Multiplier (x):");
    speedLabel.setCharacterSize(18);
    speedLabel.setFillColor(sf::Color::White);
    speedLabel.setPosition(windowSize.x / 2.f - 180.f, windowSize.y / 2.f - 10.f);

    speedInputBox.setSize(sf::Vector2f(100.f, 35.f));
    speedInputBox.setFillColor(sf::Color::White);
    speedInputBox.setOutlineThickness(2);
    speedInputBox.setOutlineColor(sf::Color::Yellow);
    speedInputBox.setPosition(windowSize.x / 2.f + 80.f, windowSize.y / 2.f - 15.f);

    speedInputText.setFont(font);
    speedInputText.setString("1");
    speedInputText.setCharacterSize(20);
    speedInputText.setFillColor(sf::Color::Black);
    speedInputText.setPosition(windowSize.x / 2.f + 90.f, windowSize.y / 2.f - 10.f);

    // Confirm Button
    confirmButton.setSize(sf::Vector2f(100.f, 40.f));
    confirmButton.setFillColor(sf::Color(100, 200, 100));
    confirmButton.setOutlineThickness(2);
    confirmButton.setOutlineColor(sf::Color::White);
    confirmButton.setPosition(windowSize.x / 2.f - 50.f, windowSize.y / 2.f + 60.f);

    confirmButtonText.setFont(font);
    confirmButtonText.setString("OK");
    confirmButtonText.setCharacterSize(24);
    confirmButtonText.setFillColor(sf::Color::Black);
    confirmButtonText.setPosition(windowSize.x / 2.f - 15.f, windowSize.y / 2.f + 65.f);

    // ScoreBoard
    scoreBoard.setSize(sf::Vector2f(400, 300));
    scoreBoard.setFillColor(sf::Color(0, 0, 0, 230));
    scoreBoard.setOutlineThickness(2);
    scoreBoard.setOutlineColor(sf::Color::White);
    scoreBoard.setOrigin(200, 0);
    scoreBoard.setPosition(windowSize.x * 0.5f, 110);

    // Read high scores
    std::ifstream readFile("highscores.txt");
    if (readFile.is_open()) {
        std::string name;
        int score;
        int i = 0;
        
        while (readFile >> name >> score && i < 5) {
            sf::Text line;
            line.setFont(font);
            std::string content = std::to_string(i + 1) + ". " + name + "   " + std::to_string(score);
            line.setString(content);
            line.setCharacterSize(25);
            line.setFillColor(sf::Color::Yellow);
            line.setPosition(window.getSize().x * 0.5f, 130 + (i * 45));
            scoreTexts.push_back(line);
            i++;
        }
        readFile.close();
    } else {
        sf::Text line("No Records Yet", font, 25);
        line.setPosition(window.getSize().x * 0.6f, 220);
        scoreTexts.push_back(line);
    }
}


void Menu::drawMenu() {
    window.clear();
    window.draw(backgroundSprite);
    window.draw(playButtonSprite);
    window.draw(exitButtonSprite);
    window.draw(settingsButton);
    window.draw(titleSprite);
    if (isScoreVisible) {
        window.draw(scoreBoard);
        for (const auto& text : scoreTexts) {
            window.draw(text);
        }
    }
    window.display();
}

void Menu::drawSettingsMenu() {
    window.clear();
    window.draw(backgroundSprite);
    window.draw(settingsButton);
    window.draw(settingsBackground);
    window.draw(settingsTitle);
    window.draw(speedLabel);
    window.draw(speedInputBox);
    window.draw(speedInputText);
    window.draw(confirmButton);
    window.draw(confirmButtonText);
    window.display();
}

void Menu::handleSettingsInput(sf::Event& event) {
    if (event.type == sf::Event::TextEntered) {
        if (event.text.unicode == 13) { // Enter - confirm and save
            try {
                float val = std::stof(settingsInputString.empty() ? "1" : settingsInputString);
                speedMultiplier = std::max(0.1f, std::min(5.f, val));
            } catch (...) {
                speedMultiplier = 1.0f;
            }
            settingsMenuVisible = false;
            settingsInputString = "1";
        } else if (event.text.unicode == 8) { // Backspace
            if (!settingsInputString.empty()) settingsInputString.pop_back();
        } else if ((event.text.unicode >= 48 && event.text.unicode <= 57) || event.text.unicode == 46) { // 0-9 or .
            if (settingsInputString.length() < 4) settingsInputString += static_cast<char>(event.text.unicode);
        }
    }
    
    speedInputText.setString(settingsInputString + "_");
}

void Menu::displayMenu() {
    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) {
                window.close();
                return;
            }

            if (settingsMenuVisible) {
                handleSettingsInput(event);
                if (event.type == sf::Event::MouseButtonPressed) {
                    auto mousePos = window.mapPixelToCoords(sf::Mouse::getPosition(window));
                    if (confirmButton.getGlobalBounds().contains(mousePos)) {
                        try {
                            float val = std::stof(settingsInputString.empty() ? "1" : settingsInputString);
                            speedMultiplier = std::max(0.1f, std::min(5.f, val));
                        } catch (...) {
                            speedMultiplier = 1.0f;
                        }
                        settingsMenuVisible = false;
                        settingsInputString = "1";
                    }
                }
            } else {
                if (event.type == sf::Event::MouseButtonPressed) {
                    if (event.mouseButton.button == sf::Mouse::Left) {
                        auto mousePos = window.mapPixelToCoords(sf::Mouse::getPosition(window));

                        if (settingsButton.getGlobalBounds().contains(mousePos)) {
                            settingsMenuVisible = true;
                            settingsInputString = std::to_string(static_cast<int>(speedMultiplier));
                            continue;
                        }

                        if (titleSprite.getGlobalBounds().contains(mousePos)) {
                            isScoreVisible = !isScoreVisible;
                        }

                        if (!isScoreVisible) {
                            if (playButtonSprite.getGlobalBounds().contains(mousePos)) {
                                playSelected = true;
                                return;
                            }
                            
                            if (exitButtonSprite.getGlobalBounds().contains(mousePos)) {
                                exitSelected = true;
                                return;
                            }
                        }
                    }
                }
            }
        }
        
        if (settingsMenuVisible) {
            drawSettingsMenu();
        } else {
            drawMenu();
        }
    }
}

bool Menu::isPlaySelected() { return playSelected; }
bool Menu::isExitSelected() { return exitSelected; }
float Menu::getSpeedMultiplier() const { return speedMultiplier; }