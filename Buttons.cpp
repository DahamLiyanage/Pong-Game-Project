#include "Buttons.hpp"

Button::Button(const char *imagePath, Vector2 imagePos, float factor)
{
    Image image = LoadImage(imagePath); //First, we will use this LoadImage method to store the image until we resize it.
    position = imagePos;

    int originalWidth = image.width;
    int originalHeight = image.height;

    //Resizing
    int newWidth = static_cast<int>(originalWidth * factor);
    int newHeight = static_cast<int>(originalHeight * factor);

    ImageResize(&image, newWidth, newHeight);

    texture = LoadTextureFromImage(image); //This uploads the given image to the gpu making it much faster to load the image onto the game window. However, we didnt use this at first.

    UnloadImage(image); //This claears up the memory.


}

Button::~Button(){
    UnloadTexture(texture);
}

void Button::Draw(){
    DrawTextureV(texture, position, WHITE);
}

bool Button::isPressed(Vector2 mousePos, bool isMousePressed)
{
    //This rectangle envelopes the button.
    Rectangle rect = {position.x, position.y, static_cast<float>(texture.width), static_cast<float>(texture.height)};

    //Chacks if the user clicks on a button.
    if (CheckCollisionPointRec(mousePos, rect) && isMousePressed){
        return true;
    }
    return false;
}
