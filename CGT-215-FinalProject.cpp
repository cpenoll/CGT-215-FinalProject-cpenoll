// CGT-215-FinalProject.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <Windows.h> //added for sleep command to control snake speed
#include <conio.h> //adding console input output library for getting characters from console window (in input function)
using namespace std;
bool gameOver;
//creating dimensions of map (20x20)
const int width = 20;
const int height = 20;
int x, y, fruitX, fruitY, score; //x and y int defining the snake head
int tailX[100], tailY[100];
int nTail; //specifies length of tail
enum eDirection { STOP = 0, LEFT, RIGHT, UP, DOWN};
eDirection dir; //variable that holds direction of snake

void Setup()
{
    gameOver = false;
    dir = STOP; //snake will not move until user moves it
    x = width / 2; //centering snake head to middle of map
    y = height / 2;
    fruitX = rand() % width;
    fruitY = rand() % height;
    score = 0;
}
void Draw()
{
    //storing cursor position & moving cursor to screen beginning to redraw over previous drawing
    //added to prevent flickering of walls caused by window screen being cleared
    COORD coord = { 0, 0 };
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);

    //system("cls"); //clear screen window (removed to test non-flickering walls)

    for (int i = 0; i < width+2; i++) //adding +2 to width so that the map walls connect fully without gaps at the end
        cout << "#"; //top wall
    cout << endl;

    for (int i = 0; i < height; i++) //printing map first row
    {
        for (int j = 0; j < width; j++)
        {
            if (j == 0) //checking
                cout << "#"; //printing wall
            if (i == y && j == x) //printing snake head as 'O' (For now)
                cout << "O";
            else if (i == fruitY && j == fruitX) //printing fruit (for now as 'F')
                cout << "F";
            else
            {
                bool print = false; //tracks where tail segment is printed with head
                for (int k = 0; k < nTail; k++) //for loop printing snake tail as fruit is eaten
                {
                    if (tailX[k] == j && tailY[k] == i)
                    {
                        cout << "o";
                        print = true;
                    }  
                }
                if (!print)
                    cout << " "; //printing blank space within map walls
           
            }


            if (j == width - 1)
                cout << "#";
        }
        cout << endl; 
    }

    for (int i = 0; i < width+2; i++)
        cout << "#"; 
    cout << endl;
    cout << "Score:" << score << endl;
}
void Input()
{
    if (_kbhit()) //keyboard key pressed
    {
        switch (_getch()) //handling controls (wasd directions)
        {
            case 'w':
                dir = UP;
                break;
            case 'a':
                dir = LEFT;
                break;
            case 's':
                dir = DOWN;
                break;
            case 'd':
                dir = RIGHT;
                break;
            case 'x': //x hit terminates game
                gameOver = true;
                break;
        }
    }
}
void Logic()
{
    int prevX = tailX[0];
    int prevY = tailY[0];
    int prev2X, prev2Y;
    tailX[0] = x; //have tailX follow X (this is allowing the tail to follow the head is the snake moves around the map)
    tailY[0] = y; //have tailY follow Y
    for (int i = 1; i < nTail; i++)
    {
        prev2X = tailX[i]; //remembering previous positions for tails
        prev2Y = tailY[i];
        tailX[i] = prevX;
        tailY[i] = prevY;
        prevX = prev2X;
        prevY = prev2Y;
    }
    switch (dir)
    {
    case UP:
        y--;
        break;
    case LEFT:
        x--;
        break;
    case DOWN:
        y++;
        break;
    case RIGHT:
        x++;
        break;
    default:
        break;
    }

    //if (x > width || x < 0 || y > height || y < 0) //**code for game terminating if snake hits wall 
        //gameOver = true;

    if (x >= width) x = 0; else if (x < 0) x = width - 1;
    if (y >= height) y = 0; else if (y < 0) y = height - 1;
    
    //game will terminate when snake hits its tail
    for (int i = 0; i < nTail; i++)
        if (tailX[i] == x && tailY[i] == y)
            gameOver = true;

    if (x == fruitX && y == fruitY)
    {
        score += 10; //adding points for score when snake goes over fruit location ("eating" the fruit)
        fruitX = rand() % width;
        fruitY = rand() % height;
        nTail++; //increase tail by 1 if fruit is eaten
    }
}
int main()
{
    Setup(); //setup function stating that while it's NOT game over, run draw, input, and logic
    while (!gameOver)
    {
        Draw();
        Input();
        Logic();

        //editing speed of snake so that there is more control (edited based on directional speed)
        if (dir == LEFT || dir == RIGHT)
        {
            Sleep(15);
        }
        Sleep(20);
        if (dir == UP || dir == DOWN)
        {
            Sleep(70);
        }
    }
    return 0;
}
