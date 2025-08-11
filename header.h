//
// Created by david on 4/25/2024.
//

#include <string>
#include <fstream>
#include <cstdlib>
#include <vector>
#include <SFML/Graphics.hpp>
#include <iostream>
#include <chrono>
#include <sstream>



using namespace std;
using namespace std::chrono;


#ifndef HEADER_H
#define HEADER_H

//-------------------------------------------------Tiles----------------------------------------------------
struct Tile{
    int pos;
    float x;
    float y;
    bool mine;
    bool isRevealed;
    bool flagcheck;
    vector<Tile*> adjacenttiles;
    int adjacenttile_c; //_c stands for count

    Tile(int pos, float x_cord, float y_cord, bool ismine)
    {
        this->pos = pos;
        this->mine = ismine;
        this->isRevealed = false;
        this->flagcheck = false;
        this->x = x_cord;
        this->y = y_cord;
    }

    void calculateNeighbors(){
        int count = 0;
        for(int i = 0; i < adjacenttiles.size(); i++){
            if(adjacenttiles[i] == nullptr || !adjacenttiles[i]->mine){
                count = count + 1;
            }
        }
        adjacenttile_c = adjacenttiles.size() - count;
    }

    void flag(){
        if(!isRevealed){
            flagcheck = true;
        }
    }

    void unflag(){
        if(!isRevealed){
            flagcheck = false;
        }
    }

    void reveal(){
        isRevealed = true;
        if(adjacenttile_c == 0){
            for(int k = 0; k < adjacenttiles.size(); k++){
                if(adjacenttiles[k] != nullptr && !(adjacenttiles[k]->isRevealed) && !(adjacenttiles[k]->flagcheck)){
                    adjacenttiles[k]->reveal();
                }
            }
        }
    }
};

//-------------------------------------------------Board----------------------------------------------------
struct Board{
    int height;
    int width;
    vector<Tile*> tiles;
    vector<string> images;
    int mines;
    int flags;
    int time;
    string gameState;

    Board(int height, int width, int mines){
        this->time = 0;
        this->gameState = "progress";
        this->height = height;
        this->width = width;
        this->mines = mines;
        this->flags = mines;
        for(int i = 0; i < (height * width); i++){
            tiles.push_back(new Tile(i, (i % width) * 32, (i / width) * 32, false));
        }
    }

    void placeFlag(Tile* cell){
        flags -= 1;
        cell->flag();
    }

    void removeFlag(Tile* cell){
        flags += 1;
        cell->unflag();
    }

    bool checkIfWon(){
        int count = 0;
        for (int i = 0; i < width * height; i++){
            if(tiles[i]->isRevealed){
                count++;
            }
        }
        if(count == width * height - mines){
            return true;
        }else{
            return false;
        }
    }

    int convertClick(int x_coordinate, int y_coordinate){
        int numSquares = x_coordinate/32 + y_coordinate/32 * width;
        return numSquares;
    }

    void drawFace(sf::RenderWindow &window){
        sf::Texture f_Text;
        if(gameState == "progress"){
            f_Text.loadFromFile(images[8]);
        }
        else if(gameState == "won"){
            f_Text.loadFromFile(images[9]);
        }
        else if(gameState == "lost"){
            f_Text.loadFromFile(images[10]);
        }
        sf::Sprite f_Sprite;
        f_Sprite.setTexture(f_Text);
        f_Sprite.setPosition((width / 2.0) * 32 - 32, 32 * (height + 0.5));
        window.draw(f_Sprite);
    }

    void drawBar(sf::RenderWindow &window, bool gamePaused){
        sf::Texture n_text;
        n_text.loadFromFile("files/images/digits.png");
        sf::Sprite n_Sprite;
        int flags2 = flags;
        n_Sprite.setTexture(n_text);
        if(flags < 0){
            flags2 = flags2 * -1;
            n_Sprite.setTextureRect(sf::IntRect(210, 0, 21, 32));
            n_Sprite.setPosition(12, 32 * (height + 0.5) + 16);
            window.draw(n_Sprite);
        }

        n_Sprite.setTextureRect(sf::IntRect(21 * ((flags2) / 100), 0, 21, 32));
        n_Sprite.setPosition(33, 32 * (height + 0.5) + 16);
        window.draw(n_Sprite);

        n_Sprite.setTextureRect(sf::IntRect(21 * (((flags2) % 100) / 10), 0, 21, 32));
        n_Sprite.setPosition(54, 32 * (height + 0.5) + 16);
        window.draw(n_Sprite);

        n_Sprite.setTextureRect(sf::IntRect(21 * ((flags2) % 10), 0, 21, 32));
        n_Sprite.setPosition(75, 32 * (height + 0.5) + 16);
        window.draw(n_Sprite);

        drawFace(window);

        n_Sprite.setTextureRect(sf::IntRect(0, 0, 64, 64));

        sf::Texture dbg_Text;
        dbg_Text.loadFromFile("files/images/debug.png");
        sf::Texture play_Text;
        play_Text.loadFromFile("files/images/play.png");
        sf::Texture p_Text;
        p_Text.loadFromFile("files/images/pause.png");
        sf::Texture leaderboardTexture;
        leaderboardTexture.loadFromFile("files/images/leaderboard.png");

        n_Sprite.setTexture(dbg_Text);
        n_Sprite.setPosition(width * 32 - 304, (height + 0.5) * 32);
        window.draw(n_Sprite);

        if(gamePaused){
            n_Sprite.setTexture(play_Text);
        }else{
            n_Sprite.setTexture(p_Text);
        }

        n_Sprite.setPosition(width * 32 - 240, (height + 0.5) * 32);
        window.draw(n_Sprite);

        n_Sprite.setTexture(leaderboardTexture);
        n_Sprite.setPosition(width * 32 - 176, (height + 0.5) * 32);
        window.draw(n_Sprite);
    }

    void drawBoard(sf::RenderWindow& window){
        sf::Texture n_Text;
        sf::Sprite n_Sprite;
        sf::Texture h_square;
        h_square.loadFromFile("files/images/tile_hidden.png");
        sf::Texture r_square;
        r_square.loadFromFile("files/images/tile_revealed.png");
        for(int i = 0; i < height*width; i++){
            if(tiles[i]->isRevealed){
                n_Sprite.setTexture(r_square);
            }else{
                n_Sprite.setTexture(h_square);
            }
            n_Sprite.setPosition(tiles[i]->x, tiles[i]->y);
            window.draw(n_Sprite);
        }
        sf::Texture f_Text;
        f_Text.loadFromFile("files/images/flag.png");
        for(int i = 0; i < height * width; i++){
            sf::Sprite f_Sprite;
            if(tiles[i]->flagcheck){
                f_Sprite.setTexture(f_Text);
                f_Sprite.setPosition(tiles[i]->x, tiles[i]->y);
                window.draw(f_Sprite);
            }
        }

        for(int i = 0; i < height * width; i++){
            if(tiles[i]->adjacenttile_c > 0 && tiles[i]->isRevealed){
                n_Text.loadFromFile(images[tiles[i]->adjacenttile_c - 1]);
                n_Sprite.setTexture(n_Text);
                n_Sprite.setPosition(tiles[i]->x, tiles[i]->y);
                window.draw(n_Sprite);
            }
        }
    }

    void drawTimer(sf::RenderWindow &window){
        sf::Texture ti_Text;
        ti_Text.loadFromFile("files/images/digits.png");
        sf::Sprite n_Sprite;
        n_Sprite.setTexture(ti_Text);
        n_Sprite.setTextureRect(sf::IntRect(21 * ((time / 60) / 10), 0, 21, 32));
        n_Sprite.setPosition((width * 32) - 97, 32 * (height + 0.5) + 16);
        window.draw(n_Sprite);
        n_Sprite.setTextureRect(sf::IntRect(21 * ((time / 60) % 10), 0, 21, 32));
        n_Sprite.setPosition((width * 32) - 76, 32 * (height + 0.5) + 16);
        window.draw(n_Sprite);
        n_Sprite.setTextureRect(sf::IntRect(21 * ((time % 60) / 10), 0, 21, 32));
        n_Sprite.setPosition((width * 32) - 54, 32 * (height + 0.5) + 16);
        window.draw(n_Sprite);
        n_Sprite.setTextureRect(sf::IntRect(21 * ((time % 60) % 10), 0, 21, 32));
        n_Sprite.setPosition((width * 32) - 33, 32 * (height + 0.5) + 16);
        window.draw(n_Sprite);
    }


    void drawMines(sf::RenderWindow& window){
        sf::Texture m_Text;
        m_Text.loadFromFile("files/images/mine.png");
        sf::Sprite m_Sprite;
        m_Sprite.setTexture(m_Text);
        for(int i = 0; i < width*height; i++){
            if(tiles[i]->mine){
                m_Sprite.setPosition(tiles[i]->x, tiles[i]->y);
                window.draw(m_Sprite);
            }
        }
    }

    void boardSetUp()
    {
        images.push_back("files/images/number_1.png");
        images.push_back("files/images/number_2.png");
        images.push_back("files/images/number_3.png");
        images.push_back("files/images/number_4.png");
        images.push_back("files/images/number_5.png");
        images.push_back("files/images/number_6.png");
        images.push_back("files/images/number_7.png");
        images.push_back("files/images/number_8.png");
        images.push_back("files/images/face_happy.png");
        images.push_back("files/images/face_win.png");
        images.push_back("files/images/face_lose.png");
        int num = mines;
        int square;
        while(num > 0){
            square = rand() % (height * width);
            if(!tiles[square]->mine){
                tiles[square]->mine = true;
                num--;
            }
        }

        Tile* c_tile;
        int tile_c;
        int row;
        int column;
        for (int i = 0; i < height * width; i++){
            c_tile = tiles[i];
            tile_c = c_tile->pos;
            column = tile_c % width;
            row = tile_c / width;

            if(column > 0 && row > 0){
                c_tile->adjacenttiles.push_back(tiles[tile_c - width - 1]);
            }else{
                c_tile->adjacenttiles.push_back(nullptr);
            }

            if(row > 0){
                c_tile->adjacenttiles.push_back(tiles[tile_c - width]);
            }else{
                c_tile->adjacenttiles.push_back(nullptr);
            }

            if(column < width -1 && row > 0){
                c_tile->adjacenttiles.push_back(tiles[tile_c - width + 1]);
            }else{
                c_tile->adjacenttiles.push_back(nullptr);
            }

            if(column > 0){
                c_tile->adjacenttiles.push_back(tiles[tile_c - 1]);
            }else{
                c_tile->adjacenttiles.push_back(nullptr);
            }

            if(column < width - 1)
            {
                c_tile->adjacenttiles.push_back(tiles[tile_c + 1]);
            }
            else
            {
                c_tile->adjacenttiles.push_back(nullptr);
            }
            if(column > 0 && row < height - 1)
            {
                c_tile->adjacenttiles.push_back(tiles[tile_c + width - 1]);
            }
            else
            {
                c_tile->adjacenttiles.push_back(nullptr);
            }
            if(row < height - 1)
            {
                c_tile->adjacenttiles.push_back(tiles[tile_c + width]);
            }
            else
            {
                c_tile->adjacenttiles.push_back(nullptr);
            }
            if(column < width - 1 && row < height - 1)
            {
                c_tile->adjacenttiles.push_back(tiles[tile_c + width + 1]);
            }
            else
            {
                c_tile->adjacenttiles.push_back(nullptr);
            }
        }
        for(int i = 0; i < width * height; i++)
        {
            tiles[i]->calculateNeighbors();
        }
    }
};


//------------------------------------------------------------------------------------------------------------

void setText(sf::Text &text, float x, float y)
{
    sf::FloatRect txtRect = text.getLocalBounds();
    text.setOrigin(txtRect.left + txtRect.width / 2.0f,txtRect.top + txtRect.height / 2.0f);
    text.setPosition(sf::Vector2f(x, y));
}



#endif