#include "button.hpp"

Button::Button() : box({0, 0, 0, 0}), texture{0}, text{0} {}
Button::Button(float x, float y, float width, float height) {
    this->box.x = x;
    this->box.y = y;
    this->box.width = width;
    this->box.height = height;
}

Button::~Button(){
    UnloadTexture(texture);
}

void Button::Draw() const {
    DrawTextureRec(texture, {box.x, box.y, box.width, box.height}, {0, 0}, WHITE);
}
void Button::SetTexture(const Image& image){
    texture = LoadTextureFromImage(image);
}
void Button::SetTexture(const Texture2D& texture){
    this->texture = texture;
}