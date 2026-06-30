#include<iostream>
#include<cstdlib>
#include<vector>
#include <conio.h>
#include <windows.h>
#include <ctime>

using namespace std;

const int   WIDTH =20;
const int HEIGHT =20;
enum directions
    {
        UP, DOWN ,LEFT ,RIGHT
    };
class Food
{
public:
    int x, y;

    void spawn()
    {
        //swap food postions
       x = rand()%WIDTH;
       y = rand()%HEIGHT;
    }


};

struct Point
{
    int x,y;



};
class Snake
{
public:
    vector<Point> body;
    directions dir;

    //snake movement
    void start ()
    {
        body.clear ();
        Point head = {WIDTH/2 , HEIGHT/2};
        body.push_back(head);
        dir = RIGHT ;


    }

    //heart of snake
    void move() {
    Point newHead = body.front();

    if (dir == UP) newHead.y--;
    if (dir == DOWN) newHead.y++;
    if (dir == LEFT) newHead.x--;
    if (dir == RIGHT) newHead.x++;

    body.insert(body.begin(), newHead);
    body.pop_back();

}
void grow() {
    Point newHead = body.front();

    if (dir == UP) newHead.y--;
    if (dir == DOWN) newHead.y++;
    if (dir == LEFT) newHead.x--;
    if (dir == RIGHT) newHead.x++;

    body.insert(body.begin(), newHead);
}

};
class Game {
public:
    Snake snake;
    Food food;
    int score;
    bool gameOver;

    void start() {
    score = 0;
    gameOver = false;
    snake.start();
    food.spawn();

}
void draw() {
    system("cls");
    for (int i = 0; i < WIDTH + 2; i++) cout << "#";
    cout << endl;

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x == 0) cout << "#";

            bool isSnake = false;
            for (auto p : snake.body) {
                if (p.x == x && p.y == y) {
                    isSnake = true;
                    break;
                }
            }

            if (isSnake) cout << "O";
            else if (x == food.x && y == food.y) cout << "F";
            else cout << " ";

            if (x == WIDTH - 1) cout << "#";
        }
        cout << endl;
    }
    // Bottom border
    for (int i = 0; i < WIDTH + 2; i++) cout << "#";
    cout << endl;

    cout << "Score: " << score << endl;
}
void input() {
    if (_kbhit()) {
        char ch = _getch();
        if (ch == 'w') snake.dir = UP;
        if (ch == 's') snake.dir = DOWN;
        if (ch == 'a') snake.dir = LEFT;
        if (ch == 'd') snake.dir = RIGHT;
    }
}

void logic() {
    snake.move();

    // check if snake ate food
    if (snake.body.front().x == food.x &&
        snake.body.front().y == food.y) {
        score++;
        snake.grow();
        food.spawn();
    }

    // check wall collision
    if (snake.body.front().x < 0 ||
        snake.body.front().x >= WIDTH ||
        snake.body.front().y < 0 ||
        snake.body.front().y >= HEIGHT) {
        gameOver = true;
    }

    // check self collision
    for (int i = 1; i < snake.body.size(); i++) {
        if (snake.body[i].x == snake.body.front().x &&
            snake.body[i].y == snake.body.front().y) {
            gameOver = true;
        }
    }
}
void run() {
    start();
    while (!gameOver) {
        draw();
        input();
        logic();
        Sleep(100);
    }
    cout << "Game Over! Final Score: " << score << endl;
}

};
int main() {
    srand(time(0));
    Game game;
    game.run();
    return 0;
}
