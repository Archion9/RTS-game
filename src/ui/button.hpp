#ifndef BUTTON_HPP
#define BUTTON_HPP

#include <raylib.h>
#include <string>

class Button final 
{
private:
    Rectangle box;
    Texture2D texture;

    size_t fontSize;
    std::string text;
    
public:
    Button();
    Button(float x, float y, float width, float height);

    ~Button();

    Button(const Button&) = delete; // Button cannot be copied
    Button& operator=(const Button&) = delete; // Button cannot be assigned to other Button


    void SetTexture(const Image& image);
    void SetTexture(const Texture2D& texture);
    void Draw() const;
    virtual void OnClick() = 0;
};

#endif