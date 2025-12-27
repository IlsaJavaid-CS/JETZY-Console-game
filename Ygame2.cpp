#include <conio.h>
#include <iostream>
#include <random>
#include <windows.h>
using namespace std;
//                                               FUNCTIONS PROROTYPES...
void printMainMaze();
void printEnemy1();
//                                                  ENEMY 1...
void eraseEnemy1(); 
void moveEnemy1();
void backEnemy1(int, int);
//                                                  ENEMY 2...
void printEnemy2();
void eraseEnemy2();
void moveEnemy2();
void backEnemy2(int, int);
//                                                 ENEMY 3....
void printEnemy3();
void eraseEnemy3();
void moveEnemy3();
void backEnemy3(int, int);
//                                                PLAYER....
void printPlayer();
void erasePlayer();
void movePlayerLeft();
void movePlayerRight();
void movePlayerUp();
void movePlayerDown();
//                                                LOGOS.....
void printInfo();
void timeOverLogo();
void pauseLogo();
void printLogo();
void setConsoleColor(int color);
string mainMenu();
void instructionsLogo();
void instructions();
void pauseGame();
void erasePauseLogo();
void gameOver();
void winGame();
//                                                    BULLET FUNCTIoNS...
void printBullet(int x, int y);
void generateBullet();
void moveBullet();
void makeBulletInactive(int index);
void eraseBullet(int x, int y);
void removeBullet(int index);
void bulletCollisionWithEnemy();
bool isPlayerEnemyCollision();
bool isEnemyBulletPlayerCollision(int enemyBulletX, int enemyBulletY);
int generateRandomNumber(int);
void createEnemyBullet();
void moveEnemyBullet();
void removeEnemyBullet(int);
void bulletCollisionWithEnemy2();
void bulletCollisionWithEnemy3();
//                                                            PRE DEFINED FUNCTIONS...
void cursor_hide();
char getCharAtxy(short int x, short int y);
void gotoxy(int x, int y);
void clearScreen();
void printEnemy();
void eraseEnemy();
void moveEnemy();


random_device rd;
mt19937 gen(rd());
//                                                GLOBAL VARIABLES.....

int directionA = 1;
int directionB = -1;
int ex1 = 20, ey1 = 22, enemyLife1 = 20; // CORDINATES OF FIRST ENEMY...
int ex2 = 8, ey2 = 4, enemyLife2 = 15;   // COORDINATES OF SECOND ENEMY...
int ex3 = 96, ey3 = 9, enemyLife3 = 10;  // COORDINATES OF THIRD ENEMY...
int enemyCount = 4;
int px = 8, py = 34;    // COORDINATES OF PLAYER...
int playerHealth = 100; // player health....
int playerLives = 10;    // Players lives...
int score = 0;
string direction1 = "left", direction2 = "right", direction3 = "up", direction4 = "down";
int bulletX[100];
int bulletY[100];
bool isBulletActive[100];
int bulletCount = 0;
int time = 0;

int enemyBulletX[100];
int enemyBulletY[100];
int enemyBulletCount = 0;                        

//                                                   MAIN MENU....     
int main()
{
    int counter;
    system("cls");
    printLogo();
    system("cls");
    string menuCount = mainMenu();
    while (menuCount != "3")
    {

        if (menuCount == "1")
        {
            system("cls");
            printMainMaze();
            printPlayer();
            printEnemy1();
            printEnemy2();
            printEnemy3();
            int enemyBulletStamp = 0;
            cursor_hide();
            while (true)
            {
                
                printInfo();
                if (GetAsyncKeyState(VK_ESCAPE))
                {
                    pauseGame();
                }
                //                      Remaining  Time ....
                gotoxy(134, 20);
                cout << "REMAINING TIME : " << 120 - time;
                counter++;
                if (counter > 11)
                {
                    time = time + 1;
                    counter = 0;
                }
                if (time == 120)
                {
                    gotoxy(70, 30);
                    cout << "Time Over....";
                    timeOverLogo();
                    Sleep(5000);
                    break;
                    time = 0;
                }
 //                                                        move player using keys... 
                if (GetAsyncKeyState(VK_LEFT))
                {
                    movePlayerLeft();
                }
                if (GetAsyncKeyState(VK_RIGHT))
                {
                    movePlayerRight();
                }
                if (GetAsyncKeyState(VK_UP))
                {
                    movePlayerUp();
                }
                if (GetAsyncKeyState(VK_DOWN))
                {
                    movePlayerDown();
                }
                if (GetAsyncKeyState(VK_SPACE) && py > 4)
                {
                    generateBullet();
                }
                if(GetAsyncKeyState('F')){
                    break;
                }
                if (enemyBulletStamp > 1)
                {
                    createEnemyBullet();
                    enemyBulletStamp = 0;
                }
                if (enemyLife1 > 0)
                {
                    moveEnemy1();
                    bulletCollisionWithEnemy();
                }
                if (enemyLife2 > 0)
                {
                    moveEnemy2();
                    bulletCollisionWithEnemy2();
                }
                if (enemyLife3 > 0)
                {
                    moveEnemy3();
                    bulletCollisionWithEnemy3();
                }
                if (isPlayerEnemyCollision())
                {
                    gotoxy(45, 15);
                    playerHealth -= 5;
                    erasePlayer();
                    px = 5;
                    py = 5;
                    printPlayer();
                    if (playerHealth <= 0 && playerLives > 0)
                    {
                        // playerHealth = 100;
                        playerLives--;
                    }
                }

                moveEnemyBullet();
                moveBullet();
 //                                               WINNING AND LOSS CONITION....               

                if (playerLives <= 0 && playerHealth <= 0)
                {
                    system("cls");
                    gameOver();
                    cin.ignore();
                    cin.get();
                    break;
                }
                if (enemyLife1 <= 0 && enemyLife2 <= 0 && enemyLife3 <= 0)
                {
                    system("cls");
                    winGame();
                    cin.ignore();
                    cin.get();
                    break;
                }
                enemyBulletStamp++;

                Sleep(30);
            }
        }
        else if (menuCount == "2")
        {
            system("cls");
            printLogo();
            instructions();
            cout << endl;
            cout << "Press any key to try again ......";
            getch();
            system("cls");
        }
        else if (menuCount == "3")
        {
            return 0;
        }
        else
        {
            cout << "Invalid option " << endl;
            cout << endl;
            cout << "Press any key to try again ......";
            getch();
        }
        menuCount = mainMenu();

    }
}
void pauseGame()
{
    pauseLogo();

                                        // Clear the initial key state to avoid immediate exit
    while (GetAsyncKeyState(VK_ESCAPE))
    {
        Sleep(1);                      // Wait for the key to be released
    }

                                       // Wait for the ESC key to resume
    while (true)
    {
        Sleep(1);                      // Prevent busy waiting

                                      // Check if ESC is pressed
        if (GetAsyncKeyState(VK_ESCAPE))
        {
            while (GetAsyncKeyState(VK_ESCAPE))
            {
                Sleep(1);         // Wait for the key to be released
            }
            break;               // Exit the loop and resume the game
        }
    }
    erasePauseLogo();
}
void gotoxy(int x, int y)
{
    COORD coordinates;
    coordinates.X = x;
    coordinates.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coordinates);
}

char getCharAtxy(short int x, short int y)
{
    CHAR_INFO ci;
    COORD xy = {0, 0};
    SMALL_RECT rect = {x, y, x, y};
    COORD coordBufSize;
    coordBufSize.X = 1;
    coordBufSize.Y = 1;
    return ReadConsoleOutput(GetStdHandle(STD_OUTPUT_HANDLE), &ci, coordBufSize, xy, &rect) ? ci.Char.AsciiChar : ' ';
}
//                                   PLAYERS MOVEMENT....
void movePlayerRight()                                        // Right Movement
{
    if (getCharAtxy(px + 12, py) == ' ')
    {
        erasePlayer();
        px = px + 1;
        printPlayer();
    }
}
void movePlayerLeft()                                       // Left Movement
{
    if (getCharAtxy(px - 1, py) == ' ')
    {
        erasePlayer();
        px = px - 1;
        printPlayer();
    }
}
void movePlayerUp()                                        // Up movement
{
    if (getCharAtxy(px, py - 1) == ' ')
    {
        erasePlayer();
        py = py - 1;
        printPlayer();
    }
}
void movePlayerDown()                                     // Down Movement
{
    if (getCharAtxy(px, py + 3) == ' ')
    {
        erasePlayer();
        py = py + 1;
        printPlayer();
    }
}
                                                    // ENEMY's FUCTIONS....
void printEnemy1()                                  // print 1st enemy....
{
    setConsoleColor(7);
    gotoxy(ex1, ey1);
    cout << "       __|__       ";
    gotoxy(ex1, ey1 + 1);
    cout << "--------(_)--------";
    gotoxy(ex1, ey1 + 2);
    cout << "  O  O       O  O  ";
}
void printEnemy2()                                // print 2nd enemy....      
{
    setConsoleColor(10);
    gotoxy(ex2, ey2);
    cout << "     __!__    ";
    gotoxy(ex2, ey2 + 1);
    cout << " _____(_)_____";
    gotoxy(ex2, ey2 + 2);
    cout << "   !  !  !    ";
}
void printEnemy3()                                  // print 3rd enemy....
{
    setConsoleColor(4);
    gotoxy(ex3, ey3);
    cout << "       __|__       ";
    gotoxy(ex3, ey3 + 1);
    cout << "--o--o--(_)--o--o--";
}

void eraseEnemy1()
{
    gotoxy(ex1, ey1);
    cout << "                   ";
    gotoxy(ex1, ey1 + 1);
    cout << "                   ";
    gotoxy(ex1, ey1 + 2);
    cout << "                   ";
}
void eraseEnemy2()
{

    gotoxy(ex2, ey2);
    cout << "              ";
    gotoxy(ex2, ey2 + 1);
    cout << "              ";
    gotoxy(ex2, ey2 + 2);
    cout << "              ";
}
void eraseEnemy3()
{
    gotoxy(ex3, ey3);
    cout << "                         ";
    gotoxy(ex3, ey3 + 1);
    cout << "                         ";
}

void moveEnemy1()
{
    eraseEnemy1();

    ex1 = ex1 + directionA;
    ey1 = ey1 + directionA;

    if (ey1 == 4 || ey1 == 35)
    {
        directionA = -directionA;
        ex1 = ex1 + directionA;
        ey1 = ey1 + directionA;
    }
    printEnemy1();
}

void moveEnemy2()
{
    eraseEnemy2();
    backEnemy2(ex2, ey2);
    if (direction2 == "left")
    {
        ex2 = ex2 - 1;
    }
    if (direction2 == "right")
    {
        ex2 = ex2 + 1;
    }
    printEnemy2();
}

void moveEnemy3()
{
    eraseEnemy3();
    backEnemy3(ex3, ey3);
    if (direction3 == "up")
    {
        ey3 = ey3 - 1;
    }
    if (direction3 == "down")
    {
        ey3 = ey3 + 1;
    }
    printEnemy3();
}

void backEnemy2(int ex2, int ey2)
{

    if (ex2 > 110)
    {
        direction2 = "left";
    }
    if (ex2 == 6)
    {
        direction2 = "right";
    }
}

void backEnemy3(int ex3, int ey3)
{
    if (ey3 == 25)
    {
        direction3 = "up";
    }
    if (ey3 == 9)
    {
        direction3 = "down";
    }
}
//                                                     PLAYERS Print....
void printPlayer()
{
    setConsoleColor(6);
    gotoxy(px, py);
    cout << "     ---|---" << endl;
    gotoxy(px, py + 1);
    cout << "*>=====[_]L)" << endl;
    gotoxy(px, py + 2);
    cout << "   -'-`-    " << endl;
}
void erasePlayer()
{
    gotoxy(px, py);
    cout << "            " << endl;
    gotoxy(px, py + 1);
    cout << "            " << endl;
    gotoxy(px, py + 2);
    cout << "            " << endl;
}
void cursor_hide()
{
    
     //   For Removing Blinking Cursor on Screen
    

    HANDLE hStdOut = NULL;
    CONSOLE_CURSOR_INFO curInfo;

    hStdOut = GetStdHandle(STD_OUTPUT_HANDLE);
    GetConsoleCursorInfo(hStdOut, &curInfo);
    curInfo.bVisible = FALSE;
    SetConsoleCursorInfo(hStdOut, &curInfo);
}
void generateBullet()                         // Player Bullet....
{
    bulletX[bulletCount] = px;
    bulletY[bulletCount] = py - 1;
    isBulletActive[bulletCount] = true;
    gotoxy(px + 1, py - 1);
    cout << " * ";
    bulletCount++;
    Sleep(30);
}

void moveBullet()
{
    for (int x = 0; x < bulletCount; x++)
    {
        if (isBulletActive[x] == true)
        {

            if (getCharAtxy(bulletX[x] + 1, bulletY[x] - 1) != ' ')
            {
                eraseBullet(bulletX[x], bulletY[x]);
                removeBullet(x);
            }
            else if (getCharAtxy(bulletX[x] + 1, bulletY[x] - 1) == ' ')
            {
                eraseBullet(bulletX[x], bulletY[x]);
                bulletY[x] = bulletY[x] - 1;
                printBullet(bulletX[x], bulletY[x]);
            }
        }
    }
    Sleep(30);
}

void printBullet(int x, int y)
{
    gotoxy(x, y);
    cout << " * ";
}
void makeBulletInactive(int index)
{
    isBulletActive[index] = false;
}

void removeBullet(int index)
{
    for (int i = index; i < bulletCount; i++)
    {
        bulletX[i] = bulletX[i + 1];
        bulletY[i] = bulletY[i + 1];
    }
    bulletCount--;
}

void eraseBullet(int x, int y)
{
    gotoxy(x, y);
    cout << "   ";
}

void bulletCollisionWithEnemy()
{
    for (int i = 0; i < bulletCount; i++)
    {
        if (isBulletActive[i] == true)
        {
            for (int j = 0; j < 12; j++)
            {

                if (bulletX[i] == ex1 + j && bulletY[i] == ey1 + 3)
                {
                    enemyLife1--;
                    score++;
                    if (enemyLife1 <= 0)
                    {
                        score += 10;
                        eraseEnemy1();
                    }
                    printInfo();
                    eraseBullet(bulletX[i], bulletY[i]);
                    removeBullet(i);
                    return;
                }
            }
        }
    }
}

void bulletCollisionWithEnemy2()
{
    for (int i = 0; i < bulletCount; i++)
    {
        if (isBulletActive[i] == true)
        {
            for (int j = 0; j < 15; j++)
            {

                if (bulletX[i] == ex2 + j && bulletY[i] == ey2 + 3)
                {
                    enemyLife2--;
                    score++;
                    if (enemyLife2 <= 0)
                    {
                        eraseEnemy2();
                        score += 10;
                    }
                    printInfo();
                    eraseBullet(bulletX[i], bulletY[i]);
                    removeBullet(i);
                    return;
                }
            }
        }
    }
}

void bulletCollisionWithEnemy3()
{
    for (int i = 0; i < bulletCount; i++)
    {
        if (isBulletActive[i] == true)
        {
            for (int j = 0; j < 20; j++)
            {

                if (bulletX[i] == ex3 + j && bulletY[i] == ey3 + 2)
                {
                    enemyLife3--;
                    score++;
                    if (enemyLife3 <= 0)
                    {
                        score += 10;
                        eraseEnemy3();
                    }
                    printInfo();
                    eraseBullet(bulletX[i], bulletY[i]);
                    removeBullet(i);
                    return;
                }
            }
        }
    }
}

bool isPlayerEnemyCollision()
{
    for (int l = 0; l < 3; l++)
    {
        for (int k = 0; k < 14; k++)
        {
            if (enemyLife1 > 0)
            {

                for (int i = 0; i < 19; i++) // enemy width
                {
                    for (int j = 0; j < 3; j++) // enemy height
                    {
                        if (px + k == ex1 + i && py + l == ey1 + j && getCharAtxy(ex1 + i, ey1 + j) != ' ')
                        {
                            return true;
                        }
                    }
                }
            }
            if (enemyLife2 > 0)
            {

                for (int i = 0; i < 15; i++) // enemy width
                {
                    for (int j = 0; j < 3; j++) // enemy height
                    {
                        if (px + k == ex2 + i && py + l == ey2 + j && getCharAtxy(ex2 + i, ey2 + j) != ' ')
                        {
                            return true;
                        }
                    }
                }
            }
            if (enemyLife3 > 0)
            {

                for (int i = 0; i < 20; i++) // enemy width
                {
                    for (int j = 0; j < 2; j++) // enemy height
                    {
                        if (px + k == ex3 + i && py + l == ey3 + j && getCharAtxy(ex3 + i, ey3 + j) != ' ')
                        {
                            return true;
                        }
                    }
                }
            }
        }
    }
    return false;
}

void createEnemyBullet()
{
    char bullet = 209;
    int index = generateRandomNumber(3);
    if (index == 1 && enemyLife1 > 0 && ey1 < 28)
    {
        enemyBulletX[enemyBulletCount] = ex1 + 9;
        enemyBulletY[enemyBulletCount] = ey1 + 4;
        gotoxy(enemyBulletX[enemyBulletCount], enemyBulletY[enemyBulletCount]);
        cout << bullet;
        enemyBulletCount++;
    }
    else if (index == 2 && enemyLife2 > 0)
    {
        enemyBulletX[enemyBulletCount] = ex2 + 7;
        enemyBulletY[enemyBulletCount] = ey2 + 4;
        gotoxy(enemyBulletX[enemyBulletCount], enemyBulletY[enemyBulletCount]);
        cout << bullet;
        enemyBulletCount++;
    }
    else if (index == 3 && enemyLife3 > 0 && ey3 < 28)
    {
        enemyBulletX[enemyBulletCount] = ex3 + 10;
        enemyBulletY[enemyBulletCount] = ey3 + 4;
        gotoxy(enemyBulletX[enemyBulletCount], enemyBulletY[enemyBulletCount]);
        cout << bullet;
        enemyBulletCount++;
    }
}

void removeEnemyBullet(int index)
{
    for (int i = index; i < enemyBulletCount; i++)
    {
        enemyBulletX[i] = enemyBulletX[i + 1];
        enemyBulletY[i] = enemyBulletY[i + 1];
    }
    enemyBulletCount--;
}

void eraseEnemyBullet(int index)
{
    gotoxy(enemyBulletX[index], enemyBulletY[index]);
    cout << ' ';
}

void moveEnemyBullet()
{
    char bullet = 209;
    for (int i = 0; i < enemyBulletCount; i++)
    {
        eraseEnemyBullet(i);
        enemyBulletY[i] = enemyBulletY[i] + 1;
        if (enemyBulletY[i] > 30)
        {
            removeEnemyBullet(i);
        }
        else if (isEnemyBulletPlayerCollision(enemyBulletX[i], enemyBulletY[i]))
        {
            removeEnemyBullet(i);
            playerHealth = playerHealth - 5;
                playerLives--;
                if (playerLives == 0){
                gameOver();
                }
            if (playerHealth <= 0 && playerLives > 0)
            {
                playerHealth = 100;
            }
            printInfo();
            return;
        }
        else
        {
            gotoxy(enemyBulletX[i], enemyBulletY[i]);
            cout << bullet;
        }
    }
}

int generateRandomNumber(int max)
{
    uniform_int_distribution<> range(1, max);
    return range(gen);
}

bool isEnemyBulletPlayerCollision(int enemyBulletX, int enemyBulletY)
{

    for (int i = 0; i < 14; i++) // player width
    {
        for (int j = 0; j < 3; j++) // player height
        {
            if (enemyBulletX == px + i && enemyBulletY == py + j)
            {
                return true;
            }
        }
    }
    return false;
}
void printLogo()
{
    setConsoleColor(13);
    cout << R"(
                                                            ========================================
                                                        ===========                           ===========
                                                    =========                                          ==========
                                                              ____._____________________________________.___.     
                                                             |    |\_   _____/\__    ___/\____    /\__  |   |     
                                                             |    | |    __)_   |    |     /     /  /   |   |     
                                                         /\__|    | |        \  |    |    /     /_  \____   |     
                                                         \________|/_______  /  |____|   /_______ \ / ______|     
                                                                           \/                    \/ \/                
                                                    *==========                                        ==========   
                                                         ==========                                 ===========   
                                                             =========================================                    
)" << endl;
}
void instructions()
{
    printLogo();
    instructionsLogo();
    setConsoleColor(8);
    cout << endl
         << endl;
    cout << "                                  1. Press Right Arrow-KEY to move right..." << endl;
    cout << "                                    -----------------------------------------" << endl;
    cout << "                                  2. Press Left Arrow-KEY to move left..." << endl;
    cout << "                                    -----------------------------------------" << endl;
    cout << "                                  3. Press Space-KEY for Player's fire ..." << endl;
    cout << "                                    -----------------------------------------" << endl;
    cout << "                                  4. Press UP Arrow-KEY to move Upside..." << endl;
    cout << "                                    -----------------------------------------" << endl;
    cout << "                                  5. Press DOWN Arrow-KEY to move downside..." << endl;
    cout << "                                    -----------------------------------------" << endl;
    cout << "                                  6. Press Esacpe to PAUSE/RESUME game..." << endl;
    cout << "                                    -----------------------------------------" << endl;
    cout << "                                    7: Complete the game within given time..." << endl;
    cout << "                                    -----------------------------------------" << endl;
    cout << "                                          Press Any Key to Continue....." << endl;
    cout << endl
         << endl;
    getch();
}
void clearScreen()
{

    system("cls");
}

void gameOver()
{
    system("cls");
    printLogo();
    setConsoleColor(4);
    cout << endl
         << endl
         << endl
         << endl;
    cout << R"(
                                                         ________                        ________                     
                                                        /  _____/_____    _____   ____   \_____  \___  __ ___________ 
                                                        /   \  ___\__  \  /     \_/ __ \   /   |   \  \/ // __ \_  __ \
                                                        \    \_\  \/ __ \|  Y Y  \  ___/  /    |    \   /\  ___/|  | \/
                                                         \______  (____  /__|_|  /\___  > \_______  /\_/  \___  >__|   
                                                                \/     \/      \/     \/          \/          \/       
)" << endl;
    cout << endl
         << endl
         << endl;
    setConsoleColor(10);

    cout << "                                                      YOUR SCORE : " << score;
}
void winGame()
{
    system("cls");
    printLogo();
    setConsoleColor(2);
    cout << endl
         << endl
         << endl
         << endl;
    cout << R"(   
                                                            _____.___.               __      __.__        
                                                            \__  |   | ____  __ __  /  \    /  \__| ____  
                                                             /   |   |/  _ \|  |  \ \   \/\/   /  |/    \ 
                                                             \____   (  <_> )  |  /  \        /|  |   |  \
                                                             / ______|\____/|____/    \__/\  / |__|___|  /
                                                             \/                            \/          \/ 
 )" << endl;

    cout << endl
         << endl
         << endl;
    setConsoleColor(4);

    cout << "                                                      YOUR SCORE : " << score;
}
void instructionsLogo()
{
    system("cls");
    printLogo();
    setConsoleColor(6);
    cout << R"(
                                     ___                 __                        __  .__                      
                                    |   | ____   _______/  |________ __ __   _____/  |_|__| ____   ____   ______
                                    |   |/    \ /  ___/\   __\_  __ \  |  \_/ ___\   __\  |/  _ \ /    \ /  ___/
                                    |   |   |  \\___ \  |  |  |  | \/  |  /\  \___|  | |  (  <_> )   |  \\___ \ 
                                    |___|___|  /____  > |__|  |__|  |____/  \___  >__| |__|\____/|___|  /____  >
                                             \/     \/                          \/                    \/     \/ 
  )" << endl;
}
void mainMenuLogo()
{
    system("cls");
    printLogo();
    setConsoleColor(1);
    cout << R"(
                                                       _____         .__            _____                        
                                                      /     \ _____  |__| ____     /     \   ____   ____  __ __  
                                                     /  \ /  \\__  \ |  |/    \   /  \ /  \_/ __ \ /    \|  |  \ 
                                                    /    Y    \/ __ \|  |   |  \ /    Y    \  ___/|   |  \  |  / 
                                                    \____|__  (____  /__|___|  / \____|__  /\___  >___|  /____/  
                                                            \/     \/        \/          \/     \/     \/ 
                                                              
)" << endl;
}
string mainMenu()
{
    cout << endl
         << endl;
    mainMenuLogo();
    string option;
    cout << endl
         << endl
         << endl;
    setConsoleColor(8);
    cout << "                                              _____________________________________________________________________   " << endl;
    cout << "                                             |                                                                     |  " << endl;
    cout << "                                             |                       Press 1 to Start                              |  " << endl;
    cout << "                                             |                                                                     |  " << endl;
    cout << "                                             |                     Press 2 For instructions                        |  " << endl;
    cout << "                                             |                                                                     |  " << endl;
    cout << "                                             |                       press 3 to exit                               |  " << endl;
    cout << "                                             |                                                                     |  " << endl;
    cout << "                                             |_____________________________________________________________________|  " << endl;
    cout << endl;
    cout << "                                                                    Enter your option below : ";
    cin >> option;
    return option;
}

void setConsoleColor(int color)
{

    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
    // Windows  call to set text color
}
void timeOverLogo()
{
    setConsoleColor(6);
    gotoxy(40, 16);
    cout << "_____  _   _      ____      ___   _      ____  ___ " << endl;
    gotoxy(40, 17);
    cout << " | |  | | | |\\/| | |_      / / \\ \\ \\  / | |_  | |_)" << endl;
    gotoxy(40, 18);
    cout << " |_|  |_| |_|  | |_|__     \\_\\_/  \\_\\/  |_|__ |_| \\ " << endl;
}
void pauseLogo()
{
    gotoxy(40, 25);
    cout << " ___    __    _     __   ____" << endl;
    gotoxy(40, 26);
    cout << "| |_)  / /\\  | | | ( (` | |_" << endl;
    gotoxy(40, 27);
    cout << "|_|   /_/--\\ \\_\\_/ _)_) |_|__" << endl;
    gotoxy(40, 29);
    cout << "Press Escape key to continue .... ";
}
void erasePauseLogo()
{
    gotoxy(40, 25);
    cout << "                             " << endl;
    gotoxy(40, 26);
    cout << "                             " << endl;
    gotoxy(40, 27);
    cout << "                             " << endl;
    gotoxy(40, 29);
    cout << "                                    ";
}
void printMainMaze()                // PRINTING MAZE...
{
    setConsoleColor(5);

    cout << "=========================================================================================================="
            "==========================="
         << endl;
    setConsoleColor(13);
    cout << "()()()()()()()()()()()()()()()()()()()()()()()()()()()()()()()()()()()()()()()()()()()()()()()()()()()()()"
            "()()()()()()()()()()()()()|"
         << endl;
    setConsoleColor(5);
    cout << "|()======================================================================================================="
            "========================()|"
         << endl;
    cout << "|()                                                                                                       "
            "                        ()|"
         << endl;
    cout << "|()                                                                                                       "
            "                        ()|"
         << endl;
    cout << "|()                                                                                                       "
            "                        ()|"
         << endl;
    cout << "|()                                                                                                       "
            "                        ()|"
         << endl;
    cout << "|()                                                                                                       "
            "                        ()|"
         << endl;
    cout << "|()                                                                                                       "
            "                        ()|"
         << endl;
    cout << "|()                                                                                                       "
            "                        ()|"
         << endl;
    cout << "|()                                                                                                       "
            "                        ()|"
         << endl;
    cout << "|()                                                                                                       "
            "                        ()|"
         << endl;
    cout << "|()                                                                                                       "
            "                        ()|"
         << endl;
    cout << "|()                                                                                                       "
            "                        ()|"
         << endl;
    cout << "|()                                                                                                       "
            "                        ()|"
         << endl;
    cout << "|()                                                                                                       "
            "                        ()|"
         << endl;
    cout << "|()                                                                                                       "
            "                        ()|"
         << endl;
    cout << "|()                                                                                                       "
            "                        ()|"
         << endl;
    cout << "|()                                                                                                       "
            "                        ()|"
         << endl;
    cout << "|()                                                                                                       "
            "                        ()|"
         << endl;
    cout << "|()                                                                                                       "
            "                        ()|"
         << endl;
    cout << "|()                                                                                                       "
            "                        ()|"
         << endl;
    cout << "|()                                                                                                       "
            "                        ()|"
         << endl;
    cout << "|()                                                                                                       "
            "                        ()|"
         << endl;
    cout << "|()                                                                                                       "
            "                        ()|"
         << endl;
    cout << "|()                                                                                                       "
            "                        ()|"
         << endl;
    cout << "|()                                                                                                       "
            "                        ()|"
         << endl;
    cout << "|()                                                                                                       "
            "                        ()|"
         << endl;
    cout << "|()                                                                                                       "
            "                        ()|"
         << endl;
    cout << "|()                                                                                                       "
            "                        ()|"
         << endl;
    cout << "|()                                                                                                       "
            "                        ()|"
         << endl;
    cout << "|()                                                                                                       "
            "                        ()|"
         << endl;
    cout << "|()                                                                                                       "
            "                        ()|"
         << endl;
    cout << "|()                                                                                                       "
            "                        ()|"
         << endl;
    cout << "|()                                                                                                       "
            "                        ()|"
         << endl;
    cout << "|()                                                                                                       "
            "                        ()|"
         << endl;
    cout << "|()                                                                                                       "
            "                        ()|"
         << endl;
    cout << "|()                                                                                                       "
            "                        ()|"
         << endl;

    // cout << "|()                                                                                                       "
    //         "                        ()|"
    //      << endl;
    // cout << "|()                                                                                                       "
    //         "                        ()|"
    //      << endl;

    cout << "|()======================================================================================================="
            "==========================="
         << endl;
    setConsoleColor(13);
    cout << "()()()()()()()()()()()()()()()()()()()()()()()()()()()()()()()()()()()()()()()()()()()()()()()()()()()()()"
            "()()()()()()()()()()()()()|"
         << endl;
    setConsoleColor(5);
    cout << "=========================================================================================================="
            "===========================";
}
void printInfo()
{
    gotoxy(134, 4);
    cout << "                    ";
    gotoxy(134, 6);
    setConsoleColor(4);
    cout << "oOoOoOo-----oOoOoO";
    gotoxy(134, 8);
    setConsoleColor(6);
    cout << "||---SCORE BOARD---||";
    gotoxy(134, 10);
    setConsoleColor(10);
    cout << "AIRJET Health:" << playerHealth << "   ";
    // gotoxy(134, 12);
    // setConsoleColor(10);
    // cout << "AIRJET Lives :" << playerLives << "   ";
    gotoxy(134, 14);
    setConsoleColor(11);
    cout << "1st Enemy Health:" << enemyLife1 << "  ";
    gotoxy(134, 16);
    setConsoleColor(11);
    cout << "2nd Enemy Health:" << enemyLife2 << "   ";
    gotoxy(134, 18);
    setConsoleColor(11);
    cout << "3rd Enemy Health:" << enemyLife3 << "   ";
    gotoxy(134, 22);
    cout << "TIME:" << time;
    setConsoleColor(4);
    gotoxy(134, 24);
    cout << "                  " << endl;
    gotoxy(134, 26);
    cout << "oOoOoOo----oOoOoOo";
}