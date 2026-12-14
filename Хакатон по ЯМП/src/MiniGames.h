#ifndef MINIGAMES_H_INCLUDED
#define MINIGAMES_H_INCLUDED

#include <iostream>
#include <conio.h>
#include <windows.h>
#include <vector>
#include <ctime>
#include <random>

using namespace std;

// Оформление интерфейса
void drawBorder(int width = 70)
{
    cout << "╔";
    for(int i = 0; i < width; i++) cout << "═";
    cout << "╗\n";
}

void drawLine(int width = 70)
{
    cout << "╠";
    for(int i = 0; i < width; i++) cout << "═";
    cout << "╣\n";
}

void drawBottom(int width = 70)
{
    cout << "╚";
    for(int i = 0; i < width; i++) cout << "═";
    cout << "╝\n";
}

void drawTitle(string title, int width = 70)
{
    drawBorder(width);
    int padding = (width - title.length()) / 2;
    cout << "║";
    for(int i = 0; i < padding; i++) cout << " ";
    cout << title;
    for(int i = 0; i < width - padding - title.length(); i++) cout << " ";
    cout << "║\n";
    drawLine(width);
}

void clearLine()
{
    cout << "\r" << string(80, ' ') << "\r";
}

// Мини-игра: Змейка для хакатона
bool playSnake()
{
    system("cls");

    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, 10);

    drawTitle(" 🐍 ХАКАТОН: ЗМЕЙКА 🐍 ", 60);

    SetConsoleTextAttribute(hConsole, 7);
    cout << "║ Задача: собери как можно больше кода (⚡)           ║\n";
    cout << "║ Управление: W A S D (или стрелки)                  ║\n";
    cout << "║ Цель: набрать 15 очков для победы в хакатоне!      ║\n";
    drawLine(60);
    cout << "║";
    SetConsoleTextAttribute(hConsole, 14);
    cout << " Нажми любую клавишу, чтобы начать... ";
    SetConsoleTextAttribute(hConsole, 7);
    cout << "║\n";
    drawBottom(60);

    _getch();

    const int width = 40;
    const int height = 20;
    int x, y, fruitX, fruitY, score = 0;
    int tailX[100], tailY[100];
    int nTail = 0;
    enum eDirecton { STOP = 0, UP, DOWN, LEFT, RIGHT };
    eDirecton dir;
    bool gameOver = false;

    // Инициализация
    srand(time(NULL));
    dir = STOP;
    x = width / 2;
    y = height / 2;
    fruitX = rand() % width;
    fruitY = rand() % height;
    score = 0;

    auto gotoxy = [](int x, int y) {
        COORD coord;
        coord.X = x;
        coord.Y = y;
        SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
    };

    auto draw = [&]() {
        system("cls");

        SetConsoleTextAttribute(hConsole, 11);
        cout << "╔";
        for(int i = 0; i < width + 2; i++) cout << "═";
        cout << "╗\n";

        for(int i = 0; i < height; i++) {
            for(int j = 0; j < width + 2; j++) {
                if(j == 0) cout << "║";
                if(i == y && j == x + 1) {
                    SetConsoleTextAttribute(hConsole, 10);
                    cout << "●";
                    SetConsoleTextAttribute(hConsole, 11);
                }
                else if(i == fruitY && j == fruitX + 1) {
                    SetConsoleTextAttribute(hConsole, 14);
                    cout << "⚡";
                    SetConsoleTextAttribute(hConsole, 11);
                }
                else {
                    bool print = false;
                    for(int k = 0; k < nTail; k++) {
                        if(tailX[k] == j - 1 && tailY[k] == i) {
                            SetConsoleTextAttribute(hConsole, 10);
                            cout << "○";
                            SetConsoleTextAttribute(hConsole, 11);
                            print = true;
                        }
                    }
                    if(!print) cout << " ";
                }
                if(j == width + 1) cout << "║";
            }
            cout << "\n";
        }

        cout << "╚";
        for(int i = 0; i < width + 2; i++) cout << "═";
        cout << "╝\n";

        SetConsoleTextAttribute(hConsole, 15);
        cout << " Счёт: " << score << " / 15 ";

        if(score >= 15) {
            SetConsoleTextAttribute(hConsole, 10);
            cout << "🏆 ПОБЕДА! 🏆";
        }

        SetConsoleTextAttribute(hConsole, 7);
    };

    auto input = [&]() {
        if(_kbhit()) {
            switch(_getch()) {
                case 'a': case 'A': case 75: dir = LEFT; break;
                case 'd': case 'D': case 77: dir = RIGHT; break;
                case 'w': case 'W': case 72: dir = UP; break;
                case 's': case 'S': case 80: dir = DOWN; break;
                case 27: gameOver = true; break;
            }
        }
    };

    auto logic = [&]() {
        int prevX = tailX[0];
        int prevY = tailY[0];
        int prev2X, prev2Y;
        tailX[0] = x;
        tailY[0] = y;

        for(int i = 1; i < nTail; i++) {
            prev2X = tailX[i];
            prev2Y = tailY[i];
            tailX[i] = prevX;
            tailY[i] = prevY;
            prevX = prev2X;
            prevY = prev2Y;
        }

        switch(dir) {
            case UP: y--; break;
            case DOWN: y++; break;
            case LEFT: x--; break;
            case RIGHT: x++; break;
        }

        if(x >= width || x < 0 || y >= height || y < 0) gameOver = true;

        for(int i = 0; i < nTail; i++) {
            if(tailX[i] == x && tailY[i] == y) gameOver = true;
        }

        if(x == fruitX && y == fruitY) {
            score++;
            fruitX = rand() % width;
            fruitY = rand() % height;
            nTail++;
        }
    };

    // Игровой цикл
    while(!gameOver && score < 15) {
        draw();
        input();
        logic();
        Sleep(100);
    }

    system("cls");

    drawTitle(score >= 15 ? " 🎉 ПОБЕДА В ХАКАТОНЕ! 🎉 " : " 😢 ПРОИГРЫШ... 😢 ", 60);

    if(score >= 15) {
        SetConsoleTextAttribute(hConsole, 10);
        cout << "║  Твоя команда впечатлила жюри! Призовое место твоё!     ║\n";
        cout << "║  Кирилл гордится тобой! Связи и репутация улучшены.    ║\n";
    } else {
        SetConsoleTextAttribute(hConsole, 12);
        cout << "║  К сожалению, вы не успели... Но опыт получен.          ║\n";
        cout << "║  Кирилл говорит: 'Ничего, в следующий раз повезёт!'     ║\n";
    }

    drawBottom(60);
    SetConsoleTextAttribute(hConsole, 7);
    cout << "\n Нажми любую клавишу для продолжения...";
    _getch();

    return score >= 15;
}

// Мини-игра: Угадай код для взлома сервера
bool hackServer()
{
    system("cls");

    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, 13);

    drawTitle(" 🔓 ВЗЛОМ СЕРВЕРА S-17 🔓 ", 60);

    SetConsoleTextAttribute(hConsole, 7);
    cout << "║ Система заблокирована! Угадай код доступа (4 цифры)    ║\n";
    cout << "║ У тебя 5 попыток.                                      ║\n";
    drawLine(60);

    srand(time(NULL));

    // Генерация кода
    int secret[4];
    for(int i = 0; i < 4; i++) {
        secret[i] = rand() % 10;
    }

    int attempts = 5;
    bool hacked = false;

    for(int attempt = 1; attempt <= attempts; attempt++) {
        clearLine();
        cout << "║ Попытка " << attempt << " из " << attempts << "                                    ║\n";
        cout << "║ Введите код (4 цифры): ";

        string guess;
        cin >> guess;

        if(guess.length() != 4) {
            cout << "║ ";
            SetConsoleTextAttribute(hConsole, 12);
            cout << "❌ Нужно ввести ровно 4 цифры!";
            SetConsoleTextAttribute(hConsole, 7);
            cout << "                           ║\n";
            Sleep(1000);
            continue;
        }

        int correct = 0;
        int misplaced = 0;
        bool usedSecret[4] = {false};
        bool usedGuess[4] = {false};

        // Проверка точных совпадений
        for(int i = 0; i < 4; i++) {
            if(guess[i] - '0' == secret[i]) {
                correct++;
                usedSecret[i] = true;
                usedGuess[i] = true;
            }
        }

        // Проверка цифр не на своих местах
        for(int i = 0; i < 4; i++) {
            if(!usedGuess[i]) {
                for(int j = 0; j < 4; j++) {
                    if(!usedSecret[j] && (guess[i] - '0' == secret[j])) {
                        misplaced++;
                        usedSecret[j] = true;
                        break;
                    }
                }
            }
        }

        cout << "║ ";
        SetConsoleTextAttribute(hConsole, 14);
        cout << "📊 Результат: " << correct << " точных, " << misplaced << " на своих местах";
        SetConsoleTextAttribute(hConsole, 7);
        cout << "            ║\n";

        if(correct == 4) {
            hacked = true;
            break;
        }
    }

    system("cls");
    drawTitle(hacked ? " 🎉 ДОСТУП ПОЛУЧЕН! 🎉 " : " 🔒 ДОСТУП ЗАБЛОКИРОВАН 🔒 ", 60);

    if(hacked) {
        SetConsoleTextAttribute(hConsole, 10);
        cout << "║  Система взломана! Секретные файлы открыты!           ║\n";
        cout << "║  Ты узнал правду о проекте 'Сингулярность'.           ║\n";
    } else {
        SetConsoleTextAttribute(hConsole, 12);
        cout << "║  Система заблокировала доступ. Защита сработала.      ║\n";
        cout << "║  Но Кирилл говорит, что можно попробовать снова...    ║\n";
    }

    drawBottom(60);
    SetConsoleTextAttribute(hConsole, 7);
    cout << "\n Нажми любую клавишу для продолжения...";
    _getch();

    return hacked;
}

// Быстрая рефлекторная игра для научного эксперимента
bool scienceTest()
{
    system("cls");

    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, 9);

    drawTitle(" 🧪 НАУЧНЫЙ ЭКСПЕРИМЕНТ 🧪 ", 60);

    SetConsoleTextAttribute(hConsole, 7);
    cout << "║ Проверка реакции: нажимай ENTER как можно быстрее!    ║\n";
    cout << "║ Когда увидишь '⚡ НАЖМИ! ⚡' - жми!                     ║\n";
    drawLine(60);
    cout << "║";
    SetConsoleTextAttribute(hConsole, 14);
    cout << " Готов? Нажми любую клавишу для начала... ";
    SetConsoleTextAttribute(hConsole, 7);
    cout << "║\n";
    drawBottom(60);

    _getch();

    int scores[5];
    bool success = true;

    for(int round = 1; round <= 5; round++) {
        system("cls");
        drawTitle("🧪 НАУЧНЫЙ ЭКСПЕРИМЕНТ", 60);

        int delay = 1000 + (rand() % 3000);

        cout << "║ Раунд " << round << " из 5                                      ║\n";
        cout << "║ ";
        for(int i = 0; i < delay / 100; i++) {
            cout << ".";
            Sleep(100);
        }

        clearLine();
        SetConsoleTextAttribute(hConsole, 14);
        cout << "║ ⚡ НАЖМИ! ⚡                                       ║\n";
        SetConsoleTextAttribute(hConsole, 7);

        auto start = chrono::steady_clock::now();
        char key = _getch();
        auto end = chrono::steady_clock::now();

        auto elapsed = chrono::duration_cast<chrono::milliseconds>(end - start).count();
        scores[round-1] = elapsed;

        clearLine();
        cout << "║ Реакция: " << elapsed << " мс                           ║\n";

        if(elapsed > 500) {
            SetConsoleTextAttribute(hConsole, 12);
            cout << "║ ❌ Слишком медленно! Алина разочарована...           ║\n";
            SetConsoleTextAttribute(hConsole, 7);
            success = false;
        } else if(elapsed > 300) {
            SetConsoleTextAttribute(hConsole, 14);
            cout << "║ 🤔 Нормально, но можно лучше...                      ║\n";
            SetConsoleTextAttribute(hConsole, 7);
        } else {
            SetConsoleTextAttribute(hConsole, 10);
            cout << "║ ✅ Отличная реакция!                                 ║\n";
            SetConsoleTextAttribute(hConsole, 7);
        }

        drawBottom(60);
        Sleep(1500);
    }

    system("cls");
    drawTitle(success ? " 🎉 ЭКСПЕРИМЕНТ УСПЕШЕН! 🎉 " : " 📉 РЕЗУЛЬТАТЫ НИЖЕ СРЕДНЕГО 📉 ", 60);

    if(success) {
        SetConsoleTextAttribute(hConsole, 10);
        cout << "║  Алина впечатлена твоими научными способностями!      ║\n";
        cout << "║  Твоя работа получает высокую оценку!                 ║\n";
    } else {
        SetConsoleTextAttribute(hConsole, 12);
        cout << "║  Результаты эксперимента средние...                   ║\n";
        cout << "║  Алина говорит: 'Нужно больше тренироваться!'         ║\n";
    }

    drawBottom(60);
    SetConsoleTextAttribute(hConsole, 7);
    cout << "\n Нажми любую клавишу...";
    _getch();

    return success;
}

#endif // MINIGAMES_H_INCLUDED
