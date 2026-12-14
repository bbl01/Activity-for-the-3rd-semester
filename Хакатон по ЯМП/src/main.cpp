#include <windows.h>
#include "Story.h"

int main()
{
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
    setlocale(LC_ALL, ".UTF8");

    Player player;

    intro(player);
    firstDay(player);
    secondYear(player);
    thirdYear(player);
    finalChapter(player);

    return 0;
}
