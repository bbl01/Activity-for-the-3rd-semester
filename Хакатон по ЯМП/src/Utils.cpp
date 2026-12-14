#include <iostream>
#include <windows.h>
#include "Utils.h"

using namespace std;

void typeText(string text, int speed)
{
    for(char c : text)
    {
        cout << c << flush;
        Sleep(speed);
    }
    cout << endl;
}

void line()
{
    cout << "\n====================================================================================\n";
}

void loadingBar()
{
    cout << "\n";
    for(int i = 0; i <= 100; i += 10)
    {
        cout << "\rЗагрузка: " << i << "%" << flush;
        Sleep(150);
    }
    cout << "\n";
}

void waitKey()
{
    cout << "\n\nНажмите Enter для продолжения...";
    cin.ignore(10000, '\n');
    cin.get();
}

void clearScreen()
{
    system("cls");
}

