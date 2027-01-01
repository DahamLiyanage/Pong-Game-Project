#include <iostream>
#include <raylib.h>
#include <vector>
#include "Buttons.hpp"

using namespace std;

Color Blue = Color{30, 120, 210, 255};
Color Dark_Blue = Color{15, 75, 150, 255};
Color Light_Blue = Color{110, 185, 245, 255};
Color Yellow = Color{243, 213, 91, 255};

int cpu_score = 0, player_score = 0; 

class Ball{
    
    public:
    float x, y;
    int speed_x, speed_y;
    int radius;

    //Defining the method of drawing the ball.
    void Draw() {
        DrawCircle(x, y, radius, Yellow);
    }

    //Updating the ball's position.
    void Update() {
        x += speed_x;
        y += speed_y;

        //The bouncing mechanic
        if ((x+radius) >= GetScreenWidth() || (x-radius) <= 0){
            speed_x *= -1;
        }
        if ((y+radius) >= GetScreenHeight() || (y-radius) <= 0){
            speed_y *= -1;
        }

        //Point System
        if ((x+radius) >= GetScreenWidth()){
            cpu_score++;
            ResetBall();
        }
        if ((x-radius) <= 0){
            player_score++;
            ResetBall();
        }
    }

    void ResetBall(){
        //The initial position of the ball
        x = GetScreenWidth() / 2;
        y = GetScreenHeight() / 2;

        vector <int> speed_choices = {1,-1}; //To make the direction the ball initially gors, random.
        speed_y *= speed_choices[GetRandomValue(0,1)];
        speed_x *= speed_choices[GetRandomValue(0,1)];

    }
};

class Paddle{
    
    protected:
    //Preventing the paddle from leaving the window.
    void LimitMovement(){
        if ((y + height) >= GetScreenHeight()){  //Something worth keep in mind is that the origin of rectangles is at their upper left corner.
            y = GetScreenHeight() - height;
        }
        if (y <= 0){
            y = 0;
        }
    }

    public:
    float x, y;
    float width, height;
    int speed;

    void Draw(){
        DrawRectangleRounded(Rectangle{x, y, width, height}, 0.8, 0, WHITE); //Making the player paddle.
    }

    void Update(){
        //I made it possible for one to use [w & s] keys to navigate the paddle apart from the arrow keys.
        if (IsKeyDown(KEY_W) || IsKeyDown(KEY_UP)){
             y -= speed;
        }
        if (IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN)){
             y += speed;
        }

        LimitMovement();
       
    }
        
};

//When creating the paddle controlled by the computer, I inherited all the classes from the player paddle to keep things from being redundant.
class CPU_Paddle : public Paddle {
    public:
    void Update(int ball_y){
        if ((y + height/2) > ball_y){
            y -= speed;
        }
        if ((y + height/2) < ball_y){
            y += speed;
        }

        LimitMovement();
    }
};

//Declaring Objects
Ball ball;

Paddle player;

CPU_Paddle cpu; 

int main () {

    cout << "Starting the game" << endl;

    const int screen_width = 1280;
    const int screen_height = 800;
    InitWindow (screen_width, screen_height, "Let's play Pong!");//Initializes the game window.
    SetTargetFPS(60); //Defines how fast the game would run. If this wasnt defined the machine would try to run the game in the maximum speed it can.

    //Initializing the ball and paddles.
    
    ball.radius = 20;
    ball.x = screen_width/2;
    ball.y = screen_height/2;
    ball.speed_x = 7;
    ball.speed_y = 7;

    player.width = 25;
    player.height = 120;
    player.x = screen_width - 35;
    player.y = screen_height/2 - 60;
    player.speed = 6;

    cpu.width = 25;
    cpu.height = 120;
    cpu.x = 10;
    cpu.y = screen_height/2 - 60;
    cpu.speed = 6;

    Texture2D background = LoadTexture("Graphics/bg.png"); //This is the bg of the main menu page.

    //Declaration and Initialization of the start and exit buttons
    Button startButton("Graphics/start_button.png", {300, 400}, 0.65);

    Button exitButton("Graphics/exit_button.png", {700, 400}, 0.65);

    bool exit = false; //This is the flag used to determine whether the current match is over.

    bool isGameStarted = false; //This game state is used to display the starting menu at the beginning and after every round.

    const char* text; //This is the variable I use to display texts on the game window.

    text = "Pong Game!";

    //Game loop
    //The window should not be closed until esc or the close button is clicked. This is checked by the WindowShouldClose() function.
    while (WindowShouldClose() == false && exit == false){

        BeginDrawing(); //Creates a Blank Canvas.
        ClearBackground(Dark_Blue); //Without this, the window wouldn't remove the previous drawings and the movements of objects would leave their trace behind.

        if (!isGameStarted){
            
            DrawTexture(background, 0, 0, WHITE); //Puts the background in the initial window.
            startButton.Draw();
            exitButton.Draw();
            DrawText(TextFormat("%s", text), screen_width/3-23, screen_height/4, 80, WHITE); //This is the snippet used to display texts.

            //Determining the outcome depending on the mouse click
            if (startButton.isPressed(GetMousePosition(), IsMouseButtonPressed(MOUSE_BUTTON_LEFT))){
                isGameStarted = true;
            }
            if (exitButton.isPressed(GetMousePosition(), IsMouseButtonPressed(MOUSE_BUTTON_LEFT))){
                exit = true;
            }
        }
        else{
           //Updating
            ball.Update();

            player.Update();

            cpu.Update(ball.y);

            //Collisions....Vector2 is a data type used to represent 2D points with two coordinates.
            if (CheckCollisionCircleRec(Vector2{ball.x, ball.y}, ball.radius, Rectangle{player.x, player.y, player.width, player.height})){
                ball.speed_x *= -1;
            }
            if (CheckCollisionCircleRec(Vector2{ball.x, ball.y}, ball.radius, Rectangle{cpu.x, cpu.y, cpu.width, cpu.height})){
                    ball.speed_x *= -1;
            }

            //Drawing
            // DrawCircle(screen_width/2, screen_height/2, 20, WHITE); Draws the ball in the middle of the window.
                
            DrawRectangle(0, 0, screen_width/2, screen_height, Blue);
            DrawCircle(screen_width/2, screen_height/2, 150, Light_Blue);
            ball.Draw();
            cpu.Draw();
            player.Draw(); //These two draw the paddles in the two corners of the window centered.
            DrawLine(screen_width/2, 0, screen_width/2, screen_height, WHITE); //Draws a line in the middle of the window.
            DrawText(TextFormat("%i", cpu_score), screen_width/4, 20, 80, WHITE);
            DrawText(TextFormat("%i", player_score), 3*screen_width/4, 20, 80, WHITE);

            if (cpu_score == 5){

                cpu_score = 0;
                player_score = 0;
                isGameStarted = false;
                text = "You lost:(";
            }
            if (player_score == 5){

                cpu_score = 0;
                player_score = 0;
                isGameStarted = false;
                text = "You won:)";
            }

        }
        

        EndDrawing(); //Ends the canvas drawing.
    }

    
    CloseWindow(); //Destroys the window.
    return 0;
}