// CGT-215-FinalProject.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <SFML/Graphics.hpp> //sfml library for window display, design, speed (clock), etc
#include <SFML/Audio.hpp>
using namespace std;
using namespace sf;
bool gameOver; //when player loses or exits, game stops

//creating sound variables for background music and eating sound
SoundBuffer eatBuffer;
Sound eatSound;
Music music;
//creating dimensions of map (20x20)
const int width = 20;
const int height = 20;
//creating full window dimensions
const int cell = 25;
const int windowWidth = 800;
const int windowHeight = 600;
//creating playfield inside the window
const int offsetX = 150; 
const int offsetY = 70;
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
    nTail = 0;
}
void Draw(RenderWindow& window) //specifying RenderWindow& window to pass into draw function
{
    window.clear(Color(154, 197, 2)); //creating lime background around playfield

    //creating title
    Font font;
    font.loadFromFile("RetroBlockRegular-Zpg8Z.ttf");
    Text title;
    title.setFont(font);
    title.setString("Final Project: Retro Snake");
    title.setFillColor(Color::Black);
    title.setCharacterSize(30);
    title.setPosition(260, 15);
    window.draw(title);

    RectangleShape playfield(Vector2f(width * cell, height * cell)); //creating the actual playfield (500x500)
    playfield.setPosition(offsetX, offsetY);
    playfield.setFillColor(Color(13, 12, 8)); //darker green playfield
    window.draw(playfield);

    //creating border for the playfield
    RectangleShape border(Vector2f(width * cell, height * cell));
    border.setPosition(offsetX, offsetY);
    border.setFillColor(Color::Transparent);
    border.setOutlineThickness(6);
    border.setOutlineColor(Color(30, 50, 30));
    window.draw(border);

    //creating snake head
    RectangleShape snake(Vector2f(cell - 2, cell -2)); //using rectangle for the snake shape. subtracting 2 to make head shape slightly smaller than cell
    snake.setFillColor(Color(33, 61, 2));
    snake.setPosition(offsetX + x * cell + 1, offsetY + y * cell + 1); //setting snake head position in window relative to playfield
    window.draw(snake);

    //creating snake tail
    for (int i = 0; i < nTail; i++) //for loop since multiple tail segments get added as snake eats fruit dot
    {
        RectangleShape tail(Vector2f(cell - 2, cell - 2));
        tail.setFillColor(Color(56, 108, 0));
        tail.setPosition(offsetX + tailX[i] * cell + 1, offsetY + tailY[i] * cell + 1); //setting where each tail segment appears in connection with snake head
        window.draw(tail);
    }

    //creating fruit
    CircleShape fruit(cell / 2 - 2); //using circle for the fruit shape
    fruit.setFillColor(Color::Red);
    fruit.setPosition(offsetX + fruitX * cell + 2, offsetY + fruitY * cell + 2);
    window.draw(fruit);

    //score update
    Font font2;
    font2.loadFromFile("retro.ttf");
    Text scoreT;
    scoreT.setFont(font2);
    scoreT.setString("Score: " + to_string(score));
    scoreT.setFillColor(Color::Black);
    scoreT.setCharacterSize(30);
    scoreT.setPosition(685, 550);
    window.draw(scoreT);

    window.display();
}

void Input(RenderWindow& window)
{
    Event event;

    while (window.pollEvent(event))
    {
        if (event.type == Event::Closed)
            window.close();

        if (event.type == Event::KeyPressed) //handling controls (wasd directions)
        {
            switch (event.key.code)
            {
            case Keyboard::W:
                if (dir != DOWN)
                    dir = UP;
                break;

            case Keyboard::A:
                if (dir != RIGHT)
                    dir = LEFT;
                break;

            case Keyboard::S:
                if (dir != UP)
                    dir = DOWN;
                break;

            case Keyboard::D:
                if (dir != LEFT)
                    dir = RIGHT;
                break;

            case Keyboard::X:
                gameOver = true;
                break;

            default:
                break;
            }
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
    {
        if (tailX[i] == x && tailY[i] == y)
            gameOver = true;
    }

    //eating the fruit
    if (x == fruitX && y == fruitY)
    {
        score += 10; //adding points for score when snake goes over fruit location ("eating" the fruit)
        fruitX = rand() % width;
        fruitY = rand() % height;
        nTail++; //increase tail by 1 if fruit is eaten
        eatSound.play();
    }
}
int main()
{
    srand(static_cast<unsigned int>(time(0))); //making fruit spawn at different spots on playfield
    RenderWindow window(VideoMode(windowWidth, windowHeight), "Retro Snake - Final");

    if (!eatBuffer.loadFromFile("fruiteat.ogg")) {
        cout << "could not load fruiteat.ogg" << endl;
        exit(1);
    }

    eatSound.setBuffer(eatBuffer);

    if (!music.openFromFile("jungle.ogg")) {
        cout << "Failed to load jungle.ogg";
        exit(2);
    }
    music.setLoop(true);
    music.play();

    Setup(); //setup function preparing game

    Clock clock; //clock timer for controlling snake speed movement
    float timer = 0;
    float delay = 0.15f; //snake speed

    while (window.isOpen() && !gameOver) //stating that while window's open & it's NOT game over, run draw, input, and logic
    {
        Input(window);
        float time = clock.restart().asSeconds();
        timer += time;

        if (timer >= delay)
        {
            Logic();
            timer = 0;
        }

        Draw(window);
    }
    return 0; //successful execution done
}