void processHighScore(sf::RenderWindow& window, int newScore) {
    sf::Font font;
    // LUU Ý: Ð?m b?o có file arial.ttf trong thu m?c assets
    if (!font.loadFromFile("assets/arial.ttf")) {
        std::cout << "Loi: Khong tim thay font assets/arial.ttf" << std::endl;
        return; 
    }

    std::vector<HighScoreEntry> scores;
    std::string filename = "highscores.txt";

    // 1. Ð?c file cu
    std::ifstream readFile(filename);
    if (readFile.is_open()) {
        std::string n;
        int s;
        while (readFile >> n >> s) {
            scores.push_back({n, s});
        }
        readFile.close();
    }

    // 2. Ch? nh?p tên n?u l?t Top 5 ho?c danh sách chua d?y
    if (scores.size() < 5 || newScore > scores.back().score) {
        
        std::string inputName = "";
        
        // --- VÒNG L?P NH?P TÊN ---
        sf::Text guideText("NEW HIGH SCORE!\nEnter Name & Press Enter:", font, 30);
        guideText.setPosition(200, 200);
        guideText.setFillColor(sf::Color::Yellow);

        sf::Text nameText("", font, 40);
        nameText.setPosition(250, 300);
        nameText.setFillColor(sf::Color::White);

        bool isTyping = true;
        while (isTyping && window.isOpen()) {
            sf::Event event;
            while (window.pollEvent(event)) {
                if (event.type == sf::Event::TextEntered) {
                    if (event.text.unicode == 13) { // Phím Enter
                        if (!inputName.empty()) isTyping = false;
                    } else if (event.text.unicode == 8) { // Phím Backspace
                        if (!inputName.empty()) inputName.pop_back();
                    } else if (event.text.unicode < 128) {
                        if (inputName.length() < 10) // Gi?i h?n 10 ký t?
                            inputName += static_cast<char>(event.text.unicode);
                    }
                }
            }
            
            nameText.setString(inputName + "_"); // D?u nháy
            
            window.clear();
            window.draw(guideText); // V? hu?ng d?n
            window.draw(nameText);  // V? tên dang gõ
            window.display();
        }

        // 3. Luu, S?p x?p và Ghi file
        scores.push_back({inputName, newScore});
        std::sort(scores.begin(), scores.end(), compareScores);
        
        if (scores.size() > 5) scores.resize(5); // C?t b?t ngu?i th? 6

        std::ofstream writeFile(filename);
        if (writeFile.is_open()) {
            for (const auto& entry : scores) {
                writeFile << entry.name << " " << entry.score << std::endl;
            }
            writeFile.close();
        }
    }
}
