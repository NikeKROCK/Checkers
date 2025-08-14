#include "GUI_classes.h"
#include<vector>
#include <iostream>
#include<Windows.h>
#include<cmath>
#include<string>
#include <SFML/Network.hpp>
#include<SFML/System.hpp>
#include<SFML/Audio.hpp>
#include<fstream>
#include<sstream>
#include <sstream>
#define TEXTURES_NUMBER 4
#define ARENA_X 100
#define ARENA_Y 0
#define ARENA_WIDTH 800
#define ARENA_HEIGHT 800

using namespace sf;

class Checker {
public:
    sf::Vector2i coords;
    bool isQueen = false, isBlack;
public:
    //constructors
    Checker(sf::Vector2i coords, bool isBlack = false, bool isQueen = false) : coords{ coords }, isBlack{ isBlack }, isQueen{ isQueen } {}
public:
    void move(std::vector<Checker>& Arena, sf::Vector2i to, bool& simpleStep, bool& captureMove, int &SelfNumber) {

        // Лямбда-функция для проверки, занята ли клетка (по любым фигурам из Arena)
        auto cellOccupied = [&Arena](const sf::Vector2i& pos) -> bool {
            for (const auto& piece : Arena)
                if (piece.coords == pos)
                    return true;
            return false;
        };

        // Лямбда для проверки продвижения в дамку (предположим доска 8x8)
        auto promoteIfNeeded = [this]() {
            const int BOARD_SIZE = 8;  // можно изменить, если доска другого размера
            if (!isQueen) {
                if (isBlack && coords.y == BOARD_SIZE - 1) {
                    isQueen = true;
                }
                else if (!isBlack && coords.y == 0) {
                    isQueen = true;
                }
            }
        };

        // Вычисляем дельты перемещения
        int dx = to.x - coords.x;
        int dy = to.y - coords.y;

        // Если ход не по диагонали, он недопустим
        if (std::abs(dx) != std::abs(dy))
            return;

        // Если шашка не дамка
        if (!isQueen) {
            // Простой ход: шаг по диагонали на 1 клетку
            if (std::abs(dx) == 1) {
                // Для обычного хода разрешён только "вперёд":
                // для черных: dy должен быть равен 1; для белых: dy должен быть равен -1.
                if ((isBlack && dy == 1) || (!isBlack && dy == -1)) {
                    if (!cellOccupied(to) && !captureMove) {
                        // можно выполнить простой ход
                        coords = to;
                        simpleStep = true;
                        promoteIfNeeded();
                        return;
                    }
                }
            }
            // Ход с атакой: прыжок через вражескую шашку (на 2 клетки по диагонали)
            if (std::abs(dx) == 2) {
                // Определяем клетку, через которую прыгаем
                sf::Vector2i mid{ coords.x + dx / 2, coords.y + dy / 2 };
                bool enemyFound = false;
                int enemyIndex = -1;
                for (int i = 0; i < Arena.size(); i++) {
                    if (Arena[i].coords == mid && Arena[i].isBlack != isBlack) {
                        enemyFound = true;
                        enemyIndex = i;
                        break;
                    }
                }
                if (enemyFound && !cellOccupied(to) && !simpleStep) {
                    // Захват: удаляем вражескую фигуру
                    coords = to;
                    Arena.erase(Arena.begin() + enemyIndex);
                    if (enemyIndex < SelfNumber)SelfNumber--;
                    captureMove = true;
                    if (!isBlack && to.y == 0) { Arena[SelfNumber].isQueen = true; }
                    if (isBlack && to.y == 7) { Arena[SelfNumber].isQueen = true; }
                    return;
                }
            }
            // Если ни простой, ни атакующий ход не подошёл, выходим (ход недопустим)
            return;
        }
        // Логика для дамки
        else {
            int steps = std::abs(dx);
            int stepX = (dx > 0) ? 1 : -1;
            int stepY = (dy > 0) ? 1 : -1;

            int enemyCount = 0;
            int enemyIndex = -1;  // индекс в Arena найденной вражеской фигуры (если есть)
            sf::Vector2i pos = coords;

            // Пробегаем по клеткам между стартом и клеткой назначения
            for (int i = 1; i < steps; i++) {
                pos.x += stepX;
                pos.y += stepY;
                // Если на данной клетке есть какая-либо фигура, ищем её в Arena
                for (size_t j = 0; j < Arena.size(); j++) {
                    if (Arena[j].coords == pos) {
                        if (Arena[j].isBlack == isBlack) {
                            // Собственная фигура – путь заблокирован, ход недопустим
                            return;
                        }
                        else {
                            // Вражеская фигура
                            enemyCount++;
                            enemyIndex = static_cast<int>(j);
                        }
                    }
                }
                if (enemyCount > 1)
                    return; // нельзя перепрыгнуть более одной фигуры за ход
            }
            // Клетка назначения должна быть свободной
            if (cellOccupied(to))
                return;

            // Если на пути нет вражеских фигур – это простой ход дамки
            if (enemyCount == 0 && !captureMove) {

                coords = to;
                simpleStep = true;
                return;
            }
            // Если обнаружена ровно одна вражеская фигура – это захват
            if (enemyCount == 1 && !simpleStep) {
                coords = to;
                Arena.erase(Arena.begin() + enemyIndex);
                if (enemyIndex < SelfNumber)SelfNumber--;
                captureMove = true;
                return;
            }
            return;
        }
    }
    
};
int main()
{
    //счёт
    int BlackWins = 0;
    int WhiteWins = 0;
    bool isWinned = false;
   
    //окно
    bool WasMouseReleased = true;
    const float ZoneScale = float(100) / 64;
    RenderWindow window(VideoMode(1800, 900), L"шашки", Style::Default);
    window.setVerticalSyncEnabled(true);
    Vector2i CursPos;

    //шрифт
    UsingFont.loadFromFile("C://Windows//Fonts//arial.ttf");
    
    //сообщения
    Text message;
    message.setCharacterSize(64);
    message.setString(L"Игра...");
    message.setPosition(1000, 50);
    message.setFont(UsingFont);
    message.setFillColor(Color::White);

    Text count;
    count.setCharacterSize(32);
    count.setPosition(1000, 0);
    count.setFont(UsingFont);
    count.setFillColor(Color::White);

    Text xx;
    xx.setCharacterSize(64);
    xx.setString(L"Игра...");
    xx.setPosition(1000, 100);
    xx.setFont(UsingFont);
    xx.setFillColor(Color::White);

    std::stringstream ss;
    ss << "B:" << BlackWins << "-" << "W:" << WhiteWins;
    count.setString(ss.str());

    //кнопки
    std::vector<Button> GUI;
    GUI.push_back(Button(0, 0, 100, 100, 1, nullptr, {}, Color(100, 250, 100)));
    GUI.push_back(Button(0, 100, 100, 100, 2, nullptr, {}, Color(100, 100, 250)));
    GUI.push_back(Button(0, 200, 100, 100, 3, nullptr, {}, Color(100, 100, 100)));
    GUI.push_back(Button(0, 300, 100, 100, 3, nullptr, {}, Color(250, 100, 100)));
    GUI[0].getText().setString(L"закончить ход");
    GUI[1].getText().setString(L"сдаться");
    GUI[2].getText().setString(L"рестарт");
    GUI[3].getText().setString(L"обнулить счёт");

    //звуки
    sf::SoundBuffer buffer;
    buffer.loadFromFile("move.wav");// тут загружаем в буфер что то
    sf::Sound sound;
    sound.setBuffer(buffer);
    
    //текстуры
    int ButtonCodeBuffer = -1;
    Texture bufferTexture;
    std::vector<Texture> textures;

    //карта
    RectangleShape Arena_Base;
    Arena_Base.setPosition(ARENA_X, ARENA_Y);
    Arena_Base.setSize(Vector2f(ARENA_WIDTH, ARENA_HEIGHT));
    Arena_Base.setFillColor(Color(120, 120, 100));
    std::vector<std::vector<RectangleShape>> Zones;    
    for (int j = 0; j < 8; j++) {
        Zones.push_back(std::vector<RectangleShape>());
        for (int i = 0; i < 8; i++) {
            //(100 + 200 * (i % 4) + 100 * (j % 2 == 0), 100 * j, 100, 100, 1, nullptr, {}, Color(120, 120, 100))
            RectangleShape bufferedRectangle = RectangleShape(Vector2f(100, 100));
            bufferedRectangle.setPosition(100 + 100 * (i % 8), 100 * j);
            bufferedRectangle.setFillColor(i % 2 == j % 2 ? Color(100, 50, 0): Color(120, 120, 100));
            Zones[j].push_back(bufferedRectangle);
        }
    }
    for (int i = 0; i < TEXTURES_NUMBER; i++) {
        bufferTexture.loadFromFile("Txt/" + std::to_string(i) + ".png");
        textures.push_back(bufferTexture);
    }
    
    //загрузка сохранений
    std::ifstream ifs("save.txt", std::ios::binary);
        int clv = 0;
        bool WasAttack = false;
        bool WasGoin = false;
        bool IsBlackTurn = false;
        int Chosen = -1;
    std::vector<Checker> Checkers;
    if(ifs.is_open()){
        int buf = 0;
        ifs.read((char*)&BlackWins, sizeof(int));
        ifs.read((char*)&WhiteWins, sizeof(int));
        ifs.read((char*)&isWinned, sizeof(bool));
        ifs.read((char*)&WasAttack, sizeof(bool));
        ifs.read((char*)&WasGoin, sizeof(bool));
        ifs.read((char*)&IsBlackTurn, sizeof(bool));
        ifs.read((char*)&Chosen, sizeof(int));
        ifs.read((char*)&buf, sizeof(int));
        int buf1{ 0 }, buf2{0};
        bool buf3{ false }, buf4{false};
        for (int i = 0; i < buf; i++) {
            ifs.read((char*)&buf1, sizeof(int));
            ifs.read((char*)&buf2, sizeof(int));
            ifs.read((char*)&buf3, sizeof(bool));
            ifs.read((char*)&buf4, sizeof(bool));
            Checkers.push_back(Checker(Vector2i(buf1,buf2),buf3,buf4));
        }
    }
    else {
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 8; j++) {
                if (j % 2 == i % 2) {
                    Checkers.push_back(Checker(sf::Vector2i(j, i)));
                    Checkers[Checkers.size() - 1].isBlack = true;
                }
            }
        }
        for (int i = 5; i < 8; i++) {
            for (int j = 0; j < 8; j++) {
                if (j % 2 == i % 2) {
                    Checkers.push_back(Checker(sf::Vector2i(j, i)));

                }
            }
        }
    }
    if (isWinned) {
        message.setString(L"Игра завершена");
        message.setFillColor(Color(150, 150, 150));
    }
    //игра
    while (window.isOpen())
    {
        //мышь
        CursPos.x = window.mapPixelToCoords(Mouse::getPosition(window)).x;
        CursPos.y = window.mapPixelToCoords(Mouse::getPosition(window)).y;
        Event event;
        while (window.pollEvent(event))
        {
            if (event.type == Event::Closed)
                window.close();
        }
        for (int i = 0; i < GUI.size(); i++) {
            GUI[i].active(false);
        }
        if (!Mouse::isButtonPressed(Mouse::Left)) {//для нажатий
            WasMouseReleased = true;
        }
        if (Mouse::isButtonPressed(Mouse::Left) && WasMouseReleased) {//хождения
            for (int i = 0; i < Zones.size(); i++) {
                for (int j = 0; j < Zones[i].size(); j++) {
                    if (Zones[i][j].getGlobalBounds().contains
                    (Mouse::getPosition(window).x, Mouse::getPosition(window).y)) {
                        if (Chosen == -1) {
                            for (int k = 0; k < Checkers.size(); k++) {
                                if (Checkers[k].coords == Vector2i(i, j) && Checkers[k].isBlack == IsBlackTurn) {
                                    Chosen = k;
                                }
                            }
                        }
                        else {
                            if (WasGoin) {
                                for (int k = 0; k < Checkers.size(); k++) {
                                    if (Checkers[k].coords == Vector2i(i, j) && Checkers[k].isBlack == IsBlackTurn) {
                                        if (k == Chosen) {
                                            Checkers[Chosen].move(Checkers, Vector2i(i, j),WasGoin,WasAttack, Chosen); 
                                            sound.play();
                                            std::stringstream ss;
                                            ss << "x:" << Checkers[Chosen].coords.x << "-" << "Y:" << Checkers[Chosen].coords.y;
                                            xx.setString(ss.str());
                                        }
                                    }
                                }
                            }
                            else {
                                if (Vector2i(i,j)==Checkers[Chosen].coords) {
                                    Chosen = -1;
                                }
                                else {
                                    sound.play();
                                    Checkers[Chosen].move(Checkers, Vector2i(i, j), WasGoin, WasAttack, Chosen);
                                    std::stringstream ss;
                                    ss << "x:" << Checkers[Chosen].coords.x << "-" << "Y:" << Checkers[Chosen].coords.y;
                                    xx.setString(ss.str());
                                }
                            }
                        }
                    }
                        //shap.getGlobalBounds().contains(Mouse::getPosition(rw).x, Mouse::getPosition(rw).y);
                }
            }
            if (WasMouseReleased) {//рекакции кнопок
                for (int i = 0; i < GUI.size(); i++) {
                    if (GUI[i].IsIn(window)) {
                        GUI[i].active(true); GUI[i].Func();
                        std::stringstream ss;
                        ss << "B:" << BlackWins << "-" << "W:" << WhiteWins;
                        count.setString(ss.str());
                        if (i == 0) { IsBlackTurn = !IsBlackTurn; 
                            Chosen = -1;
                            WasAttack = false;
                            WasGoin = false;
                            bool isEnd = true;
                            for (int i = 0; i < Checkers.size(); i++) {
                                if (Checkers[i].isBlack == IsBlackTurn) {
                                    isEnd = false;
                                    break;
                                }
                            }
                            if (isEnd) {
                                if (!isWinned) {
                                    isWinned = true;
                                    if (IsBlackTurn) {
                                        message.setString(L"Белые победили");
                                        message.setFillColor(Color::Blue);
                                        WhiteWins += 1;
                                    }
                                    else {
                                        BlackWins += 1;
                                        message.setString(L"Чёрные победили");
                                        message.setFillColor(Color::Red);
                                    }
                                }
                            }
                        }
                        if (i == 2) { 
                            Chosen = -1;
                            WasAttack = false;
                            WasGoin = false;
                            IsBlackTurn = false;
                            isWinned = false;
                            message.setString(L"Игра...");
                            message.setFillColor(Color::White);
                            Checkers = std::vector<Checker>();
                            for (int i = 0; i < 3; i++) {
                                for (int j = 0; j < 8; j++) {
                                    if (j % 2 == i % 2) {
                                        Checkers.push_back(Checker(sf::Vector2i(j, i)));
                                        Checkers[Checkers.size() - 1].isBlack = true;
                                    }
                                }
                            }
                            for (int i = 5; i < 8; i++) {
                                for (int j = 0; j < 8; j++) {
                                    if (j % 2 == i % 2) {
                                        Checkers.push_back(Checker(sf::Vector2i(j, i)));

                                    }
                                }
                            }
                        }
                        if (i == 1) {
                            if (!isWinned) {
                                isWinned = true;
                                if (IsBlackTurn) {
                                    message.setString(L"Белые победили");
                                    message.setFillColor(Color::Blue);
                                    WhiteWins += 1;
                                }
                                else {
                                    message.setString(L"Чёрные победили");
                                    message.setFillColor(Color::Red);
                                    BlackWins += 1;
                                }
                            }
                        }
                        if (i == 3) {
                            WhiteWins = 0;
                            BlackWins = 0;
                        }
                        break;
                    }
                }
                WasMouseReleased = false;
            }
        }
        window.clear(Color(50, 50, 50));
        window.draw(Arena_Base);
        for (int i = 0; i < Zones.size(); i++) {
            for (int j = 0; j < Zones[i].size(); j++) {
                if (Chosen != -1) {
                    if (Vector2i(i,j) == Checkers[Chosen].coords) {
                        Zones[i][j].setFillColor(Color(110,250,110));
                        window.draw(Zones[i][j]);
                        Zones[i][j].setFillColor(Color(100, 50, 0));
                    }
                    else {
                        window.draw(Zones[i][j]);
                    }
                        
                }
                else {
                    window.draw(Zones[i][j]);
                }

            }
        }
        for (int i = 0; i < GUI.size(); i++) {

            //if(GUI[i].IsIn(window))GUI[i].active(true);
            GUIdraw(window, GUI[i]);
        }
        //отрисовка спрайтов шашек
        for (int i = 0; i < Checkers.size(); i++) {
            Sprite Drawg;
            Drawg.setTexture((Checkers[i].isBlack ? (Checkers[i].isQueen ? textures[1] : textures[0])
                : (Checkers[i].isQueen ? textures[3] : textures[2])));
            Drawg.setPosition(Zones[Checkers[i].coords.x][Checkers[i].coords.y].getPosition());
            Drawg.setScale(ZoneScale, ZoneScale);
            window.draw(Drawg);
        }
        window.draw(message);
        window.draw(count);
        window.draw(xx);
        window.display();
    }
    //сохранение после закрытия окна
    std::ofstream ofs("save.txt", std::ios::binary);
    ofs.write((char*)&BlackWins, sizeof(int));
    ofs.write((char*)&WhiteWins, sizeof(int));
    ofs.write((char*)&isWinned, sizeof(bool));
    ofs.write((char*)&WasAttack, sizeof(bool));
    ofs.write((char*)&WasGoin, sizeof(bool));
    ofs.write((char*)&IsBlackTurn, sizeof(bool));
    ofs.write((char*)&Chosen, sizeof(int));
    clv = Checkers.size();
    ofs.write((char*)&clv, sizeof(int));
    for (int i = 0; i < clv; i++) {
        ofs.write((char*)&Checkers[i].coords.x, sizeof(int));
        ofs.write((char*)&Checkers[i].coords.y, sizeof(int));
        ofs.write((char*)&Checkers[i].isBlack, sizeof(bool));
        ofs.write((char*)&Checkers[i].isQueen, sizeof(bool));
    }
    return 0;
}   