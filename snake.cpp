#include<bits/stdc++.h>
#include<conio.h>     //Key Press kbhit
#include<windows.h>
#include <fstream>

using namespace std;

#define MAX_LENGTH 1000

//Directions

const char DIR_UP = 'U';
const char DIR_DOWN = 'D';
const char DIR_LEFT = 'L';
const char DIR_RIGHT = 'R';

int consoleWidth, consoleHeight;

void initScreen()
{
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

    // Get console size
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    GetConsoleScreenBufferInfo(hConsole, &csbi);

    consoleHeight = csbi.srWindow.Bottom - csbi.srWindow.Top + 1;
    consoleWidth  = csbi.srWindow.Right  - csbi.srWindow.Left + 1;

    // Adjust so we don't write outside screen
    consoleWidth -= 1;
    consoleHeight -= 2;

    // Hide blinking cursor (important for smooth game)
    CONSOLE_CURSOR_INFO cursorInfo;
    cursorInfo.dwSize = 1;
    cursorInfo.bVisible = FALSE;
    SetConsoleCursorInfo(hConsole, &cursorInfo);

    // Move cursor to top-left once at start
    COORD coord = {0, 0};
    SetConsoleCursorPosition(hConsole, coord);
}

void clearScreen()
{
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    COORD topLeft = {0, 0};

    DWORD written, cells = consoleWidth * consoleHeight;

    FillConsoleOutputCharacter(hConsole, ' ', cells, topLeft, &written);
    FillConsoleOutputAttribute(hConsole, 0, cells, topLeft, &written);

    SetConsoleCursorPosition(hConsole, topLeft);
}
 
struct Point
{
    int xCoord;
    int yCoord;
    Point()
    {

    }

    Point(int x , int y)
    {
        xCoord = x;
        yCoord = y;
    }
};

class Snake
{
    int length;
    char direction;
    

    public:
    Point lastTail;
    Point body[MAX_LENGTH];
    Snake(int x ,int y)
    {
        length = 1;
        body[0] = Point(x,y);
        direction = DIR_RIGHT;
    }

   

    int getLength()
     {
        return length;
     }
    
     void grow()
{
    body[length] = lastTail;  // add new segment at tail
    length++;
}
    void changeDirection(char newDirection)
    {
        if(newDirection == DIR_UP && direction != DIR_DOWN)
        {
            direction = newDirection;
        }
        else if(newDirection == DIR_DOWN && direction != DIR_UP)
        {
            direction = newDirection;
        }
        else if(newDirection == DIR_LEFT && direction != DIR_RIGHT)
        {
            direction = newDirection;
        }
        else if(newDirection == DIR_RIGHT && direction != DIR_LEFT)
        {
            direction = newDirection;
        }
    } 

     

    bool move(Point food)
    {
        lastTail = body[length-1];
        for (int i = length-1;i>0;i--)
        {
            body[i] = body[i-1];
        }
 
         int val;
        switch(direction)
        {   
           
            case DIR_UP:
             val = body[0].yCoord;
             body[0].yCoord = val-1;
             break;
            case DIR_DOWN:
             val = body[0].yCoord;
             body[0].yCoord = val+1;
             break;
            case DIR_RIGHT:
             val = body[0].xCoord;
             body[0].xCoord = val+1;
             break;
            case DIR_LEFT:  
             val = body[0].xCoord;
             body[0].xCoord = val-1;
             break;
        }
        
   

if(body[0].xCoord < 0)
    body[0].xCoord = consoleWidth - 1;

if(body[0].xCoord >= consoleWidth)
    body[0].xCoord = 0;

if(body[0].yCoord < 0)
    body[0].yCoord = consoleHeight - 1;

if(body[0].yCoord >= consoleHeight)
    body[0].yCoord = 0;
        //snake bites itself
        for(int i = 1;i<length;i++)
        {
            if(body[0].xCoord == body[i].xCoord && body[0].yCoord == body[i].yCoord)
            {
                return false;
            }
        }

        
         return true;
    }

};

class Board
{
    Snake *snake;
    const char SNAKE_BODY = 'O';
    Point food;
    const char FOOD ='*';
    int score;
    bool isPaused;
    enum GameState { START, PLAYING, GAME_OVER };
    GameState state;
    int level;
    int speed;
    int highScore;
    
    public:
    Board()
    {   
        snake = new Snake(10,10);
        score = 0;
        level = 1;
        speed = 120;
        isPaused = false;
        state = START;

        loadHighScore();
        spawnFood();

        
    }

    ~Board()
    {
        delete snake;
    }

    int getScore()
    {
        return score;
    }

    int getSpeed()
{
    return speed;
}

void loadHighScore()
{
    ifstream file("highscore.txt");

    if(file.is_open())
    {
        file >> highScore;
        file.close();
    }
    else
    {
        highScore = 0;  // default if file doesn't exist
    }
}
void saveHighScore()
{
    ofstream file("highscore.txt");

    if(file.is_open())
    {
        file << highScore;
        file.close();
    }
}

    void showStartScreen()
{
    gotoxy(consoleWidth/2 - 10, consoleHeight/2 - 2);
    cout << "SNAKE GAME";

    gotoxy(consoleWidth/2 - 15, consoleHeight/2);
    cout << "Press ENTER to Start";

    gotoxy(consoleWidth/2 - 18, consoleHeight/2 + 2);
    cout << "Use W A S D to Move | P to Pause";
}

void showGameOver()
{
    gotoxy(consoleWidth/2 - 10, consoleHeight/2 - 1);
    cout << "GAME OVER";

    gotoxy(consoleWidth/2 - 12, consoleHeight/2);
    cout << "Final Score: " << score;

    gotoxy(consoleWidth/2 - 12, consoleHeight/2 + 1);
    cout << "High Score: " << highScore;

    gotoxy(consoleWidth/2 - 18, consoleHeight/2 + 3);
    cout << "Press R to Restart or Q to Quit";
}

void resetGame()
{
    delete snake;
    snake = new Snake(10,10);
    score = 0;
    level = 1;
    speed = 120;
    isPaused = false;
    spawnFood();
}

    void spawnFood()
    {
        int x,y;
        bool onSnake;

        do{
            onSnake = false;
        x = rand() % consoleWidth;
         y = rand() % consoleHeight;

        for(int i = 0; i<snake->getLength();i++)
        {
            if(snake->body[i].xCoord == x && snake->body[i].yCoord == y)
            {
                onSnake = true;
                break;
            }
        }

    }while(onSnake);
        food = Point(x,y);
   }

    void gotoxy(int x, int y)
    {
        COORD coord;
        coord.X = x;
        coord.Y = y;
        SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE),coord);
    }

    void draw()
{
    gotoxy(0,0);

    if(state == START)
    {
        showStartScreen();
        return;
    }

    if(state == GAME_OVER)
    {
        showGameOver();
        return;
    }

    // Normal game drawing

    // Only erase tail if snake didn't just grow
if(!(food.xCoord == snake->body[0].xCoord &&
     food.yCoord == snake->body[0].yCoord))
{
    gotoxy(snake->lastTail.xCoord, snake->lastTail.yCoord);
    cout << " ";
}

    // Draw snake
    for(int i = 0; i < snake->getLength(); i++)
    {
        gotoxy(snake->body[i].xCoord, snake->body[i].yCoord);
        cout << SNAKE_BODY;
    }

    // Draw food
    gotoxy(food.xCoord, food.yCoord);
    cout << FOOD;

    // Score
    gotoxy(0, consoleHeight);
    cout << "Score: " << score<<" Level: "<<level;

    gotoxy(25, consoleHeight);
    cout << "High Score: " << highScore;

    // Pause message
    string pauseText = "PAUSED";
gotoxy(consoleWidth/2 - 5, consoleHeight/2);

if(isPaused)
{
    cout << pauseText;
}
else
{
    cout << string(pauseText.length(), ' '); // clean erase
}
}
    
   bool update()
{
    if(state != PLAYING) return true;

    if(isPaused) return true;

    bool alive = snake->move(food);

    if(!alive)
    {
        state = GAME_OVER;
        return true;  // don't exit loop
    }

    if(food.xCoord == snake->body[0].xCoord &&
       food.yCoord == snake->body[0].yCoord)
    {
        score++;
        snake->grow();
        spawnFood();


        // Update high score
    if(score > highScore)
    {
        highScore = score;
        saveHighScore();   //  save immediately
    }

        //  Increase level every 5 points
    if(score % 5 == 0)
    {
        level++;

        // Increase speed (reduce delay)
        if(speed > 30)   // limit so it doesn't become impossible
            speed -= 10;
    }
 }
   return true;
}
    void getInput()
 {
    if(!kbhit()) return;

    int key = getch();

    // START SCREEN
    if(state == START)
    {
        if(key == 13) // ENTER
        {
            clearScreen();
            state = PLAYING;

        }
        return;
    }

    // GAME OVER SCREEN
    if(state == GAME_OVER)
    {
        if(key == 'r' || key == 'R')
        {
            clearScreen();
            resetGame();
            state = PLAYING;
        }
        else if(key == 'q' || key == 'Q')
        {
            exit(0);
        }
        return;
    }

    // PAUSE
    if(key == 'p' || key == 'P')
    {
        isPaused = !isPaused;
        return;
    }

    if(isPaused) return;

    // MOVEMENT
    if(key == 'w' || key =='W')
        snake->changeDirection(DIR_UP);

    else if(key == 'a' || key =='A')
        snake->changeDirection(DIR_LEFT);

    else if(key == 's' || key =='S')
        snake->changeDirection(DIR_DOWN);

    else if(key == 'd' || key =='D')
        snake->changeDirection(DIR_RIGHT);
}
};



int main()
{
  srand(time(0));
  initScreen();
  Board board ;
  
  board.draw();

    while(true)
  {
     board.getInput();
     board.update();
     board.draw();
     Sleep(board.getSpeed());
     
  
  }
  cout<<"GAME OVER!"<<endl;
  
  
  return 0;
}
