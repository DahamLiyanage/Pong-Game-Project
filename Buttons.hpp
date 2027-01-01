#pragma once
#include <raylib.h>

class Button
{
    public:
        Button(const char* imagePath, Vector2 imagePos, float factor); //Constructor.
        ~Button(); //Destructor (To free up memory)

        void Draw();

        bool isPressed(Vector2 mousePos, bool isMousePressed);

    private:
        Texture2D texture; //image
        Vector2 position; //imagePosition

};