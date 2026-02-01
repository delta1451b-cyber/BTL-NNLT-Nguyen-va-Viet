#ifndef MENU_H
#define MENU_H

#include <SFML/Graphics.hpp>

class Menu {
public:
    Menu(sf::RenderWindow& window);
    void displayMenu();
    bool isPlaySelected();
    bool isExitSelected();
    float getSpeedMultiplier() const;

private:
    void drawMenu();
    void drawSettingsMenu();
    void handleSettingsInput(sf::Event& event);

    sf::RenderWindow& window;
    sf::Texture backgroundTexture, playButtonTexture, exitButtonTexture, titleTexture;
    sf::Sprite backgroundSprite, playButtonSprite, exitButtonSprite, titleSprite;

    bool playSelected;
    bool exitSelected;
    bool settingsMenuVisible;
    bool isScoreVisible;
    
    float speedMultiplier;     // Speed multiplier (default 1.0)
    std::string settingsInputString;

    // Settings button
    sf::RectangleShape settingsButton;

    // Settings UI
    sf::RectangleShape settingsBackground;
    sf::Text settingsTitle;
    sf::Text speedLabel;
    sf::RectangleShape speedInputBox;
    sf::Text speedInputText;
    sf::RectangleShape confirmButton;
    sf::Text confirmButtonText;

    // HighScore
    sf::RectangleShape scoreBoard;
    sf::Font font;
    std::vector<sf::Text> scoreTexts;
};

#endif