#include <cmath>
#include <algorithm>
#include <iostream>

#include "decors.hpp"
#include "utilities.h"

void Decors::Move(float secondes)
{
    return;
}

SDL_Texture* Decors::GetTexture()
{
    return texture;
}

void Decors::SetTexture(SDL_Texture* new_texture)
{
    texture = new_texture;
    return;
}

SDL_FRect* Decors::GetRect()
{
    return &rect;
}

void Decors::SetRect(SDL_FRect new_rect)
{
    rect = new_rect;
    return;
}

float Decors::GetFactor()
{
    return 0;
}

void Decors::SetFactor(float value)
{
    return;
}

float Moving_Decors::GetFactor()
{
    return factor;
}

void Moving_Decors::SetFactor(float value)
{
    factor = value;
    return;
}

void Moving_Decors::Move(float secondes)
{
    const float longueur = std::sqrt(1 / factor);
    if (longueur > 0.0f) {
        rect.x += -1 / longueur * SPEED * secondes;
    }
    if (rect.x < -rect.w) rect.x = rect.w - 1;

}

