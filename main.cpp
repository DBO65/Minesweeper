#include "header.h"

int main() {
    bool running = true;
    string Height, Width, Mines;
    int Mine_c, Row_c, Col_c;  // _c stands for count
    ifstream file("files/config.cfg");
    getline(file, Width);
    getline(file, Height);
    getline(file, Mines);
    Mine_c = stoi(Mines);
    Row_c = stoi(Height);
    Col_c = stoi(Width);

    int width = Col_c * 32;
    int height = Row_c * 32 + 100;

    sf::RenderWindow welcomeWindow(sf::VideoMode(width, height), "Welcome Window", sf::Style::Close);

    sf::Font font;
    font.loadFromFile("files/font.ttf");

    sf::Text Project;
    Project.setFont(font);
    Project.setString("WELCOME TO MINESWEEPER!");
    Project.setCharacterSize(24);
    Project.setFillColor(sf::Color::White);
    Project.setStyle(sf::Text::Bold | sf::Text::Underlined);
    setText(Project, width / 2, height / 2 - 150);

    sf::Text U_prompt; //U_prompt stands for User Prompt
    U_prompt.setFont(font);
    U_prompt.setString("Enter your name:");
    U_prompt.setCharacterSize(20);
    U_prompt.setFillColor(sf::Color::White);
    U_prompt.setStyle(sf::Text::Bold);
    setText(U_prompt, width / 2, height / 2 - 75);

    string name = "";
    sf::Text username;
    username.setFont(font);
    username.setString(name);
    username.setCharacterSize(18);
    username.setFillColor(sf::Color::Yellow);
    username.setStyle(sf::Text::Bold);
    setText(username, width / 2, height / 2 - 45);

    sf::Texture LB_texture;  //LB stands for Leaderboard
    LB_texture.loadFromFile("files/images/leaderboard.png");
    sf::Sprite LB_Sprite;
    LB_Sprite.setTexture(LB_texture);
    LB_Sprite.setPosition((Col_c * 32) - 176, 32 * (Row_c + 0.5));

    while(welcomeWindow.isOpen()) {
        sf::Event event;
        while(welcomeWindow.pollEvent(event)) {
            if(event.type == sf::Event::Closed) {
                welcomeWindow.close();
                running = false;
            }
            if (event.type == sf::Event::TextEntered){
                if(event.text.unicode == 13 && name.length() > 0){
                    welcomeWindow.close();
                }
                if (isalpha(static_cast<char>(event.text.unicode)) && name.length() < 10){
                    if(name.length() == 0){
                        name += toupper(static_cast<char>(event.text.unicode));
                    }else{
                        name += tolower(static_cast<char>(event.text.unicode));
                    }
                }
                if(event.text.unicode == 8 && name.length() > 0){
                    name.pop_back();
                }
            }
        }
        welcomeWindow.clear(sf::Color::Blue);
        welcomeWindow.draw(Project);
        welcomeWindow.draw(U_prompt);
        username.setString(name + "|");
        setText(username, width / 2, height / 2 - 45);
        welcomeWindow.draw(username);
        welcomeWindow.display();
    }

    bool ifDebuggingMode = false;
    bool ifPause = false;
    sf::RenderWindow gameWindow(sf::VideoMode(Col_c * 32, Row_c * 32 + 100), "Minesweeper", sf::Style::Close);

    if(running){
        Board GAME = Board(Row_c, Col_c, Mine_c);
        GAME.boardSetUp();
        int pauseTime = 0;
        auto t1 = high_resolution_clock::now();
        auto t2 = high_resolution_clock::now();
        auto t3 = high_resolution_clock::now();
        auto t4 = high_resolution_clock::now();
        auto t5 = duration_cast<seconds>(t3 - t1);
        auto t6 = duration_cast<seconds>(t4 - t2);
        while (gameWindow.isOpen()) {
            sf::Event click;
            while (gameWindow.pollEvent(click)) {
                if (click.type == sf::Event::Closed){
                    gameWindow.close();
                    return 0;
                }
                else if (click.type == sf::Event::MouseButtonPressed){
                    Tile *mySquare;
                    if (click.mouseButton.button == sf::Mouse::Left){
                        if (click.mouseButton.x < 32 * Col_c && click.mouseButton.y < 32 * Row_c && !ifPause){
                            mySquare = GAME.tiles[GAME.convertClick(click.mouseButton.x, click.mouseButton.y)];
                            if (mySquare->mine){
                                if (!mySquare->flagcheck){
                                    GAME.gameState = "lost";
                                }
                            }else{
                                if (GAME.gameState == "progress"){
                                    if (!mySquare->flagcheck){
                                        mySquare->reveal();
                                        if (GAME.checkIfWon()) {
                                            GAME.gameState = "won";
                                            GAME.flags = GAME.mines;
                                            for (int i = 0; i < Row_c * Col_c; i++){
                                                if (GAME.tiles[i]->mine){
                                                    GAME.placeFlag(GAME.tiles[i]);
                                                }
                                            }
                                            GAME.drawBoard(gameWindow);
                                            GAME.drawFace(gameWindow);
                                            gameWindow.display();
                                        }
                                    }
                                }
                            }
                        }else if (click.mouseButton.x >= (Col_c * 32 - 304) && click.mouseButton.x <= (Col_c * 32 - 240) && click.mouseButton.y >= (32 * (Row_c + 0.5)) && click.mouseButton.y <= (32 * (Row_c + 0.5) + 64)){
                            if (GAME.gameState == "progress"){
                                if (ifDebuggingMode){
                                    ifDebuggingMode = false;
                                }else{
                                    ifDebuggingMode = true;
                                }
                            }
                        }else if (click.mouseButton.x >= (Col_c * 32 - 240) && click.mouseButton.x <= (Col_c * 32 - 176) && click.mouseButton.y >= (32 * (Row_c + 0.5)) && click.mouseButton.y <= (32 * (Row_c + 0.5) + 64) && GAME.gameState == "progress"){
                            if (!ifPause){
                                t2 = high_resolution_clock::now();
                            }else{
                                t4 = high_resolution_clock::now();
                                t6 = duration_cast<seconds>(t4 - t2);
                                pauseTime += t6.count();
                            }
                            ifPause = !ifPause;
                        }
                        else if (click.mouseButton.x >= (Col_c / 2 * 32 - 32) && click.mouseButton.x <= (Col_c / 2 * 32 + 32) && click.mouseButton.y >= (32 * (Row_c + 0.5)) && click.mouseButton.y <= (32 * (Row_c + 0.5) + 64)){
                            ifDebuggingMode = false;
                            t1 = high_resolution_clock::now();
                            pauseTime = 0;

                            Board game2 = Board(Row_c, Col_c, Mine_c);
                            GAME = game2;
                            GAME.boardSetUp();
                        }
                    }
                    else if (click.mouseButton.button == sf::Mouse::Right && GAME.gameState == "progress" && !ifPause){
                        if (click.mouseButton.x < (32 * Col_c) && click.mouseButton.y < (32 * Row_c)){
                            if(GAME.tiles[GAME.convertClick(click.mouseButton.x, click.mouseButton.y)]->flagcheck){
                                GAME.removeFlag(GAME.tiles[GAME.convertClick(click.mouseButton.x, click.mouseButton.y)]);
                            }else{
                                GAME.placeFlag(GAME.tiles[GAME.convertClick(click.mouseButton.x, click.mouseButton.y)]);
                            }
                        }
                    }
                }

                if (click.type == sf::Event::MouseButtonPressed) {
                    sf::Mouse mouse;
                    int x = mouse.getPosition(gameWindow).x;
                    int y = mouse.getPosition(gameWindow).y;
                    if (LB_Sprite.getGlobalBounds().contains(x, y)){
                        int leaderWidth = Col_c * 16;
                        int leaderHeight = (Row_c * 16) + 50;
                        sf::RenderWindow leaderboardWindow(sf::VideoMode(Col_c * 16, (Row_c * 16) + 50), "Minesweeper");
                        sf::Text leaderText("LEADERBOARD", font, 20);
                        leaderText.setFillColor(sf::Color::White);
                        leaderText.setStyle(sf::Text::Underlined | sf::Text::Bold);
                        leaderText.setPosition(10, 10);
                        leaderText.move(leaderWidth / 3.5, (leaderHeight / 2) - 120);

                        ifstream file("files/leaderboard.txt");
                        if (!file.is_open()){
                            cerr << "Error opening leaderboard file." << endl;
                            return 1;
                        }

                        vector<pair<string, string>> leaderboardEntries;
                        string line;
                        while (getline(file, line)){
                            stringstream ss(line);
                            string time, name;
                            if (getline(ss, time, ',') && getline(ss, name)){
                                leaderboardEntries.push_back(make_pair(time, name));
                            }
                        }
                        file.close();

                        int rank = 1;
                        string combinedString = "";
                        for (int i = 0; i < 5; i++){
                            leaderboardEntries[i].second = leaderboardEntries[i].second.substr(1);
                            cout << leaderboardEntries[i].second;
                        }
                        for (const auto &entry : leaderboardEntries){
                            if (rank <= 5){
                                combinedString += to_string(rank) + ".\t" + entry.first + "\t" + entry.second + "\n\n";
                            }
                            rank++;
                        }
                        sf::Text combinedText(combinedString, font, 18);
                        combinedText.setFillColor(sf::Color::White);
                        combinedText.setStyle(sf::Text::Bold);
                        combinedText.setPosition(1, 1); // Align to the left
                        combinedText.move(leaderWidth / 5, (leaderHeight / 2) - 50); // Center horizontally

                        while (leaderboardWindow.isOpen()){
                            sf::Event leaderboardEvent;
                            while (leaderboardWindow.pollEvent(leaderboardEvent)){
                                if (leaderboardEvent.type == sf::Event::Closed){
                                    leaderboardWindow.close();
                                }
                            }
                            leaderboardWindow.clear(sf::Color::Blue);
                            leaderboardWindow.draw(leaderText);
                            leaderboardWindow.draw(combinedText);
                            leaderboardWindow.display();
                        }
                    }
                }
            }
            gameWindow.clear(sf::Color::White);

            if (GAME.gameState == "progress"){
                if (ifPause == false){
                    t3 = high_resolution_clock::now();
                    t5 = duration_cast<seconds>(t3 - t1);
                    GAME.time = t5.count();
                    GAME.time -= pauseTime;
                }
            }

            GAME.drawBoard(gameWindow);
            if(ifDebuggingMode == true){
                GAME.drawMines(gameWindow);
            }
            else if (GAME.gameState == "lost"){
                GAME.drawMines(gameWindow);
            }

            GAME.drawTimer(gameWindow);
            GAME.drawBar(gameWindow, ifPause);
            gameWindow.display();
        }
    }
    return 0;
}
