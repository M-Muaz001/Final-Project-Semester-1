#include <iostream>
#include <conio.h>
#include <windows.h>
#include <fstream>
#include <cstdlib>
#include <ctime>

using namespace std;

const int ROWS = 20;
const int COLS = 30;

struct Player
{
    int col;
    int score;
    int lives;
};

struct Item
{
    int row;
    int col;
    char type;
};

char grid[ROWS][COLS];
Player p1,p2;
Item items[100];
int itemCount = 0;
//info of members
void display_info()
{
    cout << "********************************************" << endl;
    cout << "*** PROGRAMMING FUNDAMENTALS-LAB ***" << endl;
    cout << "*** FINAL PROJECT ***" << endl;
    cout << "*** FA25-BSE-206 ***" << endl;
    cout << "*** FA25-BSE-242 ***" << endl;
    cout << "*** MUHAMMAD MUAZ ***" << endl;
    cout << "*** MUHAMMAD MOIZ ***" << endl;
    cout << "********************************************" << endl;
}
// Initialize grid background with dots
void initGrid()
{
    for (int i=0; i<ROWS; i++)
        for (int j=0; j<COLS; j++)
            grid[i][j] = '.';
}
// Select Difficulty
int Difficultylevel()
 {
    int level;
    cout << "\n***Difficulty Levels***" << endl;
    cout << "Easy = 1 \nMedium = 2 \nHard = 3\n" << endl;
    cout << "Select Difficulty Level: ";
    cin >> level;
    if (level == 1)
        return 300;
    else if (level == 2)
        return 200;
    else
        return 115;
}
// Spawn items Fruits or Bombs
void spawnItems()
{
    if (itemCount >= 100)
        return;
    items[itemCount].row = 0;
    items[itemCount].col = rand()%COLS;
    if (rand()%100 < 68)
        items[itemCount].type = 'F';
    else
        items[itemCount].type = 'B';
    itemCount++;
}
// Move items down
void moveItems()
{
    for (int i=0; i<itemCount; i++)
    {
        items[i].row++;
        if (items[i].row >= ROWS)
        {
                items[i] = items[itemCount-1];
            itemCount--;
            i--;
        }
    }
}
// Check catches of a player
void checkCatches(Player &p)
{
    for (int i=0; i<itemCount; i++)
    {
        // Check collision
        if (items[i].row==ROWS-1 && items[i].col>=p.col && items[i].col<p.col+5)
        {
            if (items[i].type == 'F')
                p.score += 10;
            else
            {
                p.score += -5;
                p.lives--;
            }
            // Remove item
                items[i] = items[itemCount-1];
            itemCount--;
            i--;
        }
    }
}
// Player Movement
void movePlayer(Player &p, char direction)
{
    if (direction=='F' && p.col>0)
        p.col--;
    else if (direction=='H' && p.col<COLS-5)
        p.col++;
}
// Display the grid, items and baskets
void drawGrid()
{
    system("cls");
    cout << "****Catch the Falling Fruit****" << endl;
    char display[ROWS][COLS];
    for (int i=0; i<ROWS; i++)
        for (int j=0; j<COLS; j++)
            display[i][j] = grid[i][j];

    for (int k=0; k<itemCount; k++)
        display[items[k].row][items[k].col] = items[k].type;

    for (int i=0; i<ROWS; i++)
    {
        for (int j=0; j<COLS; j++)
        {
            // Player 1 basket
            if (i == ROWS-1 && j>=p1.col && j<p1.col+5)
            {
                cout << "|_1_|";
                j += 4;
            }
            // Player 2 basket
            else if (i == ROWS - 1 && j>=p2.col && j<p2.col+5)
            {
                cout << "|_2_|";
                j += 4;
            }
            // Otherwise print grid cell
            else
            {
                cout << display[i][j];
            }
        }
        cout << endl;
    }
    cout << "\nPlayer 1 (A / D) and Player 2 (J / L)" << endl;
    cout << "\nF = +10, B = -5" << endl;
    cout << "\nP1 Score: " << p1.score << " Lives: " << p1.lives << endl;
    cout << "P2 Score: " << p2.score << " Lives: " << p2.lives << endl;
}
// Save scores into file
void saveScores()
{
    ofstream file("scores.txt", ios::app); //keeps history
    file << "-------------------" << endl;
    file << "Player 1 Score: " << p1.score << endl;
    file << "Player 2 Score: " << p2.score << endl;
    file << "-------------------" << endl;
    file.close();
}

int main()
{
    int sleep_time;
    int Cooldown=0;
    srand(time(0));
    display_info();
    sleep_time=Difficultylevel();
    initGrid();

    p1.col = 0;
    p1.score = 0;
    p1.lives = 3;
    p2.col = COLS - 5;
    p2.score = 0;
    p2.lives = 3;
    while (true)
    {
        if (_kbhit())
        {
            char ch=_getch();
            if(ch=='q' || ch=='Q')
                break;
            if (ch=='a' || ch=='A')
                movePlayer(p1, 'F');
            if (ch=='d' || ch=='D')
                movePlayer(p1, 'H');
            if (ch=='j' || ch=='J')
                movePlayer(p2, 'F');
            if (ch=='l' || ch=='L')
                movePlayer(p2, 'H');
        }
        if (Cooldown<=0)
        {
            spawnItems();
            Cooldown = 4 + rand()%7;
        }
        else
            Cooldown--;

        moveItems();
        checkCatches(p1);
        checkCatches(p2);
        drawGrid();
        Sleep(sleep_time);

        if (p1.lives<=0 || p2.lives<=0)
            break;
    }
     if(p1.score > p2.score)
            cout << "Player 1 Wins!" << endl;
        else if(p1.score < p2.score)
            cout << "Player 2 Wins!" << endl;
        else
            cout << "Tie!" << endl;
    saveScores();
    cout << "Game Over! Scores saved in scores.txt" << endl;
    return 0;
}
