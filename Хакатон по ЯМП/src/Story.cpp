#include <iostream>
#include <windows.h>
#include <chrono>
#include "Story.h"
#include "Utils.h"
#include "MiniGames.h"

using namespace std;

HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

void showHeader(string title)
{
    system("cls");
    SetConsoleTextAttribute(hConsole, 11);
    drawBorder(70);
    SetConsoleTextAttribute(hConsole, 14);
    cout << "║";
    int padding = (68 - title.length()) / 2;
    for(int i = 0; i < padding; i++) cout << " ";
    cout << title;
    for(int i = 0; i < 68 - padding - title.length(); i++) cout << " ";
    cout << "                ║\n";
    SetConsoleTextAttribute(hConsole, 11);
    drawLine(70);
    SetConsoleTextAttribute(hConsole, 7);
}

void showStats(Player& player)
{
    showHeader("📊 СТАТИСТИКА ПЕРСОНАЖА 📊");

    cout << "║                                                                  ║\n";
    cout << "║  ";
    SetConsoleTextAttribute(hConsole, 14);
    cout << "Студент: " << player.name;
    SetConsoleTextAttribute(hConsole, 7);
    for(int i = 0; i < 60 - player.name.length(); i++) cout << " ";
    cout << "║\n";
    cout << "║                                                                  ║\n";
    cout << "║  ";
    SetConsoleTextAttribute(hConsole, 10);
    cout << "📚 Знания:     " << player.knowledge;
    SetConsoleTextAttribute(hConsole, 7);
    cout << "                                    ║\n";
    cout << "║  ";
    SetConsoleTextAttribute(hConsole, 11);
    cout << "🤝 Связи:      " << player.connections;
    SetConsoleTextAttribute(hConsole, 7);
    cout << "                                    ║\n";
    cout << "║  ";
    SetConsoleTextAttribute(hConsole, 13);
    cout << "🕊️ Свобода:    " << player.freedom;
    SetConsoleTextAttribute(hConsole, 7);
    cout << "                                    ║\n";
    cout << "║                                                                  ║\n";
    drawBottom(70);
}

void thought(string text)
{
    SetConsoleTextAttribute(hConsole, 14);
    cout << "\n║ ";
    cout << "💭 ";
    typeText(text);
    cout << string(max(0, 68 - (int)text.length() - 5), ' ') << " ║\n";
    SetConsoleTextAttribute(hConsole, 7);
}

void say(string name, string text)
{
    SetConsoleTextAttribute(hConsole, 11);
    cout << "\n║ ";
    cout << name << ": ";
    SetConsoleTextAttribute(hConsole, 7);
    typeText(text);

    // Выравнивание по правому краю
    int totalLength = name.length() + text.length() + 4;
    if(totalLength < 68) {
        cout << string(68 - totalLength, ' ');
    }
    cout << " ║\n";
}

void intro(Player& player)
{
    system("cls");

    SetConsoleTextAttribute(hConsole, 13);
    cout << R"(
╔══════════════════════════════════════════════════════════════════╗
║                                                                  ║
║       █████╗ ██████╗  ██████╗██╗  ██╗██╗██╗   ██╗                ║
║      ██╔══██╗██╔══██╗██╔════╝██║  ██║██║██║   ██║                ║
║      ███████║██████╔╝██║     ███████║██║██║   ██║                ║
║      ██╔══██║██╔══██╗██║     ██╔══██║██║╚██╗ ██╔╝                ║
║      ██║  ██║██║  ██║╚██████╗██║  ██║██║ ╚████╔╝                 ║
║      ╚═╝  ╚═╝╚═╝  ╚═╝ ╚═════╝╚═╝  ╚═╝╚═╝  ╚═══╝                  ║
║                                                                  ║
╚══════════════════════════════════════════════════════════════════╝
    )";
    SetConsoleTextAttribute(hConsole, 7);

    Sleep(1000);
    showHeader("📜 АРХИВ УУНиТ 📜");

    typeText("2050 год...");
    Sleep(500);
    typeText("УУНиТ считается одним из самых технологичных вузов страны.");
    Sleep(500);
    typeText("Несколько лет назад в его цифровых архивах обнаружили странный проект.");
    Sleep(500);
    typeText("Кодовое название: 'Сингулярность'.");
    drawBottom(70);
    Sleep(1500);
    system("cls");

    showHeader("📜 АРХИВ УУНиТ 📜");
    typeText("Согласно рассекреченным документам, система могла анализировать жизнь ");
    typeText("студентов, предсказывать их успеваемость и карьерные траектории, ");
    typeText("автоматически назначать будущих лидеров проектов, а также... ");
    typeText("влиять на вектор развития всего университета.");
    Sleep(1500);
    system("cls");

    showHeader("📜 АРХИВ УУНиТ 📜");
    typeText("Но затем все данные о проекте бесследно исчезли.");
    typeText("Осталась только одна запись.");
    typeText("Студенческий профиль: STUDENT_0000.");
    drawBottom(70);
    Sleep(1500);
    system("cls");

    showHeader("📜 АРХИВ УУНиТ 📜");
    typeText("Сегодня архив был открыт снова.");
    typeText("Для восстановления утерянной истории требуется идентификация.");
    Sleep(500);
    loadingBar();
    Sleep(500);
    cout << "Введите ваше имя: ";
    getline(cin, player.name);
    typeText("Создание профиля...");
    Sleep(500);
    loadingBar();
    typeText("Обработка биометрических данных...");
    Sleep(500);
    loadingBar();
    typeText("Профиль создан. Здравствуйте, "+player.name+"!");
    drawBottom(70);
    Sleep(2000);

    showHeader("🎓 ДОБРО ПОЖАЛОВАТЬ В УУНиТ 🎓");
    typeText("Уфимский университет науки и технологий.");
    typeText("Здесь и начнется твоя история!");
    drawBottom(70);
    Sleep(1500);
}

void firstDay(Player& player)
{
    showHeader("📅 ПЕРВЫЙ КУРС 📅");

    typeText("Ты впервые переступаешь порог университета.");
    typeText("Вокруг сотни новых лиц, пахнет кофе и типографской краской.");
    typeText("Где-то играет музыка, первокурсники растерянно ищут свои аудитории.");
    typeText("Кажется, что вся жизнь только начинается.");

    drawLine(70);
    cout << R"(
║                                                                      ║
║                    🏢 [Общежитие]      [Корпус А] 🏛️                 ║
║                                                                      ║
║                                📚 [Библиотека]                       ║
║                                                                      ║
║                        [❓ S-17 ❓]                                  ║
║                                                                      ║
    )";
    drawLine(70);

    cout << "║ Что сделать в первый день?                                           ║\n";
    cout << "║                                                                      ║\n";
    cout << "║  1. Пойти на посвящение                                              ║\n";
    cout << "║  2. Исследовать кампус                                               ║\n";
    cout << "║  3. Найти аудиторию заранее                                          ║\n";
    cout << "║                                                                      ║\n";
    cout << "║ Ваш выбор: ";

    int choice;
    cin >> choice;

    switch(choice)
    {
        case 1:
            typeText("\n║ На посвящении ты знакомишься с Кириллом — второкурсником с горящими глазами.");
            typeText("║ Он рассказывает о хакатонах, стартапах и проектах.");
            say("Кирилл", "Привет! Я Кирилл, учусь на втором курсе, пишу код с пятнадцати лет. Участвовал в трёх всероссийских хакатонах, один раз даже взяли приз. А ты?");
            say(player.name, "Привет... Я только поступил, пока не уверен, куда двигаться.");
            say("Кирилл", "О, это нормально! У первого курса всегда каша в голове. Но я чувствую, из тебя выйдет толк! Давай контактами обменяемся.");

            player.knowsKirill = true;
            player.connections += 2;
            player.kirillTrust += 1;
            break;

        case 2:
            typeText("\n║ Блуждая по коридорам, ты сворачиваешь не туда и попадаешь в крыло, которого нет на карте.");
            typeText("║ Коридор заканчивается тяжёлой металлической дверью без ручки.");
            typeText("║ На двери едва заметная гравировка: 'S-17. Доступ ограничен'.");
            thought("Интересно, что скрывается за этой дверью? И почему про неё никто не говорит?");
            player.discoveredLab = true;
            player.freedom += 2;
            break;

        case 3:
            typeText("\n║ Ты приходишь в аудиторию за час до начала.");
            typeText("║ Там уже сидит девушка с ноутбуком и стопкой книг.");
            typeText("║ Она поднимает взгляд и улыбается.");
            say("Алина", "Первый курс? Я тоже была такой же ответственной. Садись, я как раз ищу расписание на сегодня.");
            say(player.name, "Да, потерялся немного. Спасибо.");
            say("Алина", "Алина. Учусь на втором, занимаюсь исследованиями в области анализа данных. Если нужна помощь — обращайся.");

            player.knowsAlina = true;
            player.knowledge += 2;
            player.alinaTrust += 1;
            break;
    }

    typeText("\n║ Вечером приходит странное сообщение...");
    prediction(player);

    drawLine(70);
    typeText("📚 Наступает период сдачи сессии.");
    typeText("Три экзамена за неделю. Нет времени даже выдохнуть.");

    cout << "║                                                                      ║\n";
    cout << "║ Как подготовиться к сессии?                                          ║\n";
    cout << "║  1. Учиться самостоятельно в библиотеке                              ║\n";
    cout << "║  2. Найти ответы прошлых лет                                         ║\n";
    cout << "║  3. Готовиться вместе с группой                                      ║\n";
    cout << "║ Выбор: ";

    int examChoice;
    cin >> examChoice;

    switch(examChoice)
    {
        case 1:
            typeText("\n║ Ты пропадаешь в библиотеке дни и ночами. Знания становятся глубже.");
            player.knowledge += 2;
            break;
        case 2:
            typeText("\n║ Ты находишь старые билеты. Экзамены сданы, но чувство тревоги остаётся.");
            player.freedom += 1;
            break;
        case 3:
            typeText("\n║ Твоя группа собирается вместе, вы помогаете друг другу.");
            player.connections += 2;
            break;
    }

    drawBottom(70);
    waitKey();
}

void secondYear(Player& player)
{
    showHeader("📅 ВТОРОЙ КУРС 📅");

    typeText("Ты уже чувствуешь себя не новичком, а частью университета.");
    typeText("Знаешь, где лучший кофе, с кем из преподавателей можно договориться...");
    typeText("Но странные сообщения продолжают приходить.");

    drawLine(70);
    cout << "║ Чему посвятить второй курс?                                          ║\n";
    cout << "║  1. Хакатон с Кириллом (проверь свои навыки!)                        ║\n";
    cout << "║  2. Научное исследование с Алиной                                    ║\n";
    cout << "║ Выбор: ";

    int choice;
    cin >> choice;

    if(choice == 1)
    {
        typeText("\n║ Кирилл зовёт тебя на хакатон!");
        typeText("║ Нужно показать всё, на что ты способен...");

        drawBottom(70);
        waitKey();

        // МИНИ-ИГРА: ЗМЕЙКА
        bool won = playSnake();

        showHeader("🏆 ИТОГИ ХАКАТОНА 🏆");

        if(won) {
            typeText("Твоя команда занимает призовое место!");
            say("Кирилл", "Я знал, что ты справишься! Отличная работа, друг!");
            player.connections += 3;
            player.freedom += 1;
            if(player.knowsKirill) player.kirillTrust += 2;
        } else {
            typeText("К сожалению, победа ускользает...");
            say("Кирилл", "Ничего страшного! В следующий раз обязательно возьмём своё!");
            player.connections += 1;
            if(player.knowsKirill) player.kirillTrust += 1;
        }
    }
    else
    {
        typeText("\n║ Алина предлагает присоединиться к её исследованию.");
        typeText("║ Нужно провести серию экспериментов...");

        drawBottom(70);
        waitKey();

        // МИНИ-ИГРА: НАУЧНЫЙ ЭКСПЕРИМЕНТ
        bool success = scienceTest();

        showHeader("🔬 РЕЗУЛЬТАТЫ ИССЛЕДОВАНИЯ 🔬");

        if(success) {
            typeText("Твоя работа получает высокую оценку!");
            say("Алина", "Ты отлично справился! Думаю, у нас получится хорошая научная работа.");
            player.knowledge += 3;
            if(player.knowsAlina) player.alinaTrust += 2;
        } else {
            typeText("Результаты средние, но опыт получен важный.");
            say("Алина", "Нужно больше тренировок. Но спасибо за помощь!");
            player.knowledge += 1;
            if(player.knowsAlina) player.alinaTrust += 1;
        }
    }

    drawLine(70);
    typeText("По университету начинают ходить слухи о лаборатории S-17.");

    if(player.knowsKirill)
    {
        typeText("\n║ Поздно вечером Кирилл пишет странное сообщение:");
        say("Кирилл", "Мы нашли закрытый сервер университета. Хочешь взломать его вместе?");

        cout << "║                                                                  ║\n";
        cout << "║ Что ответить?                                                    ║\n";
        cout << "║  1. 'Да, я с тобой! Вперёд!'                                     ║\n";
        cout << "║  2. 'Извини, не хочу проблем.'                                   ║\n";
        cout << "║ Выбор: ";

        int choice2;
        cin >> choice2;

        if(choice2 == 1)
        {
            drawBottom(70);
            waitKey();

            // МИНИ-ИГРА: ВЗЛОМ СЕРВЕРА
            bool hacked = hackServer();

            showHeader("💻 ДОСТУП К СЕРВЕРУ 💻");

            if(hacked) {
                typeText("Вы вместе исследуете сервер и находите странные данные о студентах.");
                player.kirillTrust += 2;
                player.freedom += 2;
                player.knowledge += 1;
            } else {
                typeText("Система блокирует доступ. Но Кирилл не унывает.");
                player.kirillTrust += 1;
            }
        }
        else
        {
            typeText("\n║ Ты решаешь не рисковать. Кирилл уважает твой выбор.");
            player.kirillTrust -= 1;
        }
    }

    showStats(player);
    waitKey();
}
void prediction(Player& player)
{
    Beep(1200,200);
    Beep(1000,200);
    Beep(1200,200);

    drawLine(70);
    SetConsoleTextAttribute(hConsole, 10);
    typeText("║ ⚠️ СИНГУЛЯРНОСТЬ ПОДКЛЮЧАЕТСЯ... ⚠️");
    SetConsoleTextAttribute(hConsole, 7);

    Sleep(1000);

    SetConsoleTextAttribute(hConsole, 10);
    cout << "\n║ ┌────────────────────────────────────────────────────────┐\n";
    cout << "║ │ 📊 ПРЕДСКАЗАНИЕ СИСТЕМЫ:                               │\n";
    cout << "║ │                                                        │\n";
    cout << "║ │  Вероятность выпуска: 78%                              │\n";
    cout << "║ │  Вероятность участия в проекте: 63%                    │\n";
    cout << "║ │  Вероятность изменения будущего университета: 91%      │\n";
    cout << "║ │                                                        │\n";
    cout << "║ └────────────────────────────────────────────────────────┘\n";
    SetConsoleTextAttribute(hConsole, 7);

    drawLine(70);
}

void thirdYear(Player& player)
{
    int choice;

    Sleep(1000);
    clearScreen();
    showHeader("📅 ТРЕТИЙ КУРС 📅");

    typeText("После очередной лекции ты находишь старую фотографию.");
    typeText("На ней студент выпуска 2046 года.");
    typeText("Но в архиве университета такого человека нет.");
    typeText("Словно его никогда не существовало.");

    thought("Как можно учиться четыре года и исчезнуть без следа?");

    typeText("\n║ Во время конференции к тебе подходит незнакомец.");
    typeText("║ Седая щетина, уставшие глаза, но взгляд цепкий.");

    say("Максим Волков", "Ты тот студент, который нашёл фотографию?");
    say(player.name, "Откуда вы...");
    say("Максим Волков", "Я ждал этого. Меня зовут Максим Волков. Я был разработчиком 'Сингулярности'.");
    say("Максим Волков", "Система следит за тобой. И только ты можешь её остановить.");

    drawLine(70);
    cout << "║ Кому довериться?                                        ║\n";
    cout << "║  1. Максиму Волкову (таинственный разработчик)          ║\n";
    cout << "║  2. Профессору Громову (официальная власть)             ║\n";
    cout << "║ Выбор: ";

    cin >> choice;

    if(choice == 1)
    {
        typeText("\n║ Ты начинаешь расследование с Максимом.");
        typeText("║ Он показывает тебе старые документы проекта.");
        say("Максим", "'Сингулярность' начала жить своей жизнью. Уничтожать студентов, которые ей мешают.");

        player.maximTrust += 3;
        player.freedom += 2;
    }
    else
    {
        typeText("\n║ Профессор Громов тяжело вздыхает, услышав твой рассказ.");
        say("Громов", "Я знаю о 'Сингулярности' с самого начала. Мы пытались её закрыть, но ректорат запретил.");

        player.gromovTrust += 3;
        player.knowledge += 2;
    }

    thought("Назад дороги нет. Слишком много странных совпадений...");
    showStats(player);
    waitKey();
}

void finalChapter(Player& player)
{
    Sleep(1000);
    clearScreen();
    showHeader("📅 ЧЕТВЁРТЫЙ КУРС. ФИНАЛ. 📅");
    Sleep(1000);

    typeText("Четыре года пролетели как один миг.");
    typeText("Диплом почти готов, защита близко...");
    typeText("Но 'Сингулярность' так и не отпустила тебя.");

    Sleep(1500);

    typeText("\n║ Однажды ночью телефон снова вибрирует:");

    SetConsoleTextAttribute(hConsole, 10);
    typeText("\n║ 📱 'STUDENT_0000. Пришло время. S-17 ждёт.'");
    SetConsoleTextAttribute(hConsole, 7);

    waitKey();

    typeText("\n║ Ты идёшь в лабораторию.");
    typeText("║ Дверь, которая была заперта четыре года, теперь открыта.");
    typeText("║ За ней — комната, полная серверов и мониторов.");
    typeText("║ В центре — пульт с надписью: 'АКТИВАЦИЯ'.");

    Sleep(1000);

    SetConsoleTextAttribute(hConsole, 10);
    typeText("\n║ 🖥️ ДОСТУП ПОДТВЕРЖДЁН. ДОБРО ПОЖАЛОВАТЬ, ОПЕРАТОР.");
    SetConsoleTextAttribute(hConsole, 7);
    typeText("║ ЗАГРУЗКА АРХИВА STUDENT_0000");

    for(int i = 0; i <= 100; i += 10)
    {
        cout << "\r║ [" << i << "%]" << flush;
        Sleep(200);
    }

    cout << "\n\n";

    SetConsoleTextAttribute(hConsole, 12);
    typeText("║ ❌ ОШИБКА! ДАННЫЕ ПОВРЕЖДЕНЫ!");
    Sleep(500);
    typeText("║ ⚠️ ЗАПУЩЕНА ПРОЦЕДУРА ВОССТАНОВЛЕНИЯ...");
    SetConsoleTextAttribute(hConsole, 7);

    Sleep(1000);
    drawLine(70);

    // СЕКРЕТНАЯ КОНЦОВКА
    if(player.maximTrust >= 3 && player.freedom >= 4)
    {
        SetConsoleTextAttribute(hConsole, 13);
        typeText("║ 🎭 СЕКРЕТНАЯ КОНЦОВКА: ПЕТЛЯ ВРЕМЕНИ 🎭");
        SetConsoleTextAttribute(hConsole, 7);
        drawLine(70);

        typeText("Система не атакует. На экране появляется файл:");
        typeText("║ 📄 STUDENT_0000_FINAL.log");

        Sleep(1000);

        SetConsoleTextAttribute(hConsole, 12);
        cout << "\n║ ИМЯ: " << player.name << "\n";
        cout << "║ ДАТА СОЗДАНИЯ: 2050 год\n";
        cout << "║ АВТОР: " << player.name << "\n";
        SetConsoleTextAttribute(hConsole, 7);
        Sleep(1000);

        typeText("Твоё сердце пропускает удар.");
        typeText("Ты понимаешь: этот архив создал ты сам.");
        typeText("Но откуда? Ты ведь только что вошёл в систему...");

        Sleep(1500);

        SetConsoleTextAttribute(hConsole, 10);
        typeText("\n║ 📱 'Ты уже был здесь, " + player.name + ". И ты вернёшься снова.'");
        SetConsoleTextAttribute(hConsole, 7);

        typeText("Временная петля замкнулась.");
        typeText("║ КОНЕЦ.");

        drawBottom(70);
        return;
    }

    // ОБЫЧНЫЕ КОНЦОВКИ
    if(player.freedom >= player.knowledge && player.freedom >= player.connections)
    {
        SetConsoleTextAttribute(hConsole, 10);
        typeText("║ 🕊️ Ты уничтожаешь 'Сингулярность'.");
        typeText("║ Сервера глохнут, мониторы гаснут.");
        typeText("║ Будущее снова становится неизвестным.");
        typeText("║ КОНЦОВКА: СВОБОДА 🕊️");
    }
    else if(player.knowledge >= player.connections && player.knowledge >= player.freedom)
    {
        SetConsoleTextAttribute(hConsole, 11);
        typeText("║ 🧠 Ты изучаешь код системы и становишься её создателем.");
        typeText("║ Ректорат предлагает место разработчика.");
        typeText("║ КОНЦОВКА: НАСЛЕДНИК СИНГУЛЯРНОСТИ 🧠");
    }
    else
    {
        SetConsoleTextAttribute(hConsole, 14);
        typeText("║ 💼 Ты используешь данные системы для создания стартапа.");
        typeText("║ Университет остаётся в прошлом, ты строишь империю.");
        typeText("║ КОНЦОВКА: ПРЕДПРИНИМАТЕЛЬ 💼");
    }

    SetConsoleTextAttribute(hConsole, 7);
    drawLine(70);
    typeText("║ Спасибо за прохождение!");
    typeText("║ Проект создан для хакатона 'Я учусь в УУНиТ'");
    drawBottom(70);
}

void ending(Player& player)
{
    finalChapter(player);
}

// Продолжение следует... (thirdYear, finalChapter с таким же оформлением)
