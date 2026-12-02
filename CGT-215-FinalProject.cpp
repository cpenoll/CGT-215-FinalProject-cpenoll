// CGT-215-FinalProject.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <Windows.h> 
#include <conio.h> //adding console input output library for getting characters from console window (in input function)
using namespace std;
bool gameOver;
//creating dimensions of map (20x20)
const int width = 20;
const int height = 20;
int x, y, fruitX, fruitY, score; //x and y int defining the snake head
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
    system("cls"); //clear screen window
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
                cout << " "; //printing blank space within map walls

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
    if (x > width || x < 0 || y > height || y < 0) //game terminates if snake hits wall 
        gameOver = true;
    if (x == fruitX && y == fruitY)
    {
        score += 10;
        fruitX = rand() % width;
        fruitY = rand() % height;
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
            Sleep(5);
        }
        Sleep(20);
        if (dir == UP || dir == DOWN)
        {
            Sleep(60);
        }
    }
    return 0;
}
