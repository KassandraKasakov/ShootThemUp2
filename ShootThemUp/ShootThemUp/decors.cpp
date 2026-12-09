#include <cmath>
#include <algorithm>

#include "decors.hpp"
#include "utilities.h"

void Decors::Move(float secondes)
{
    const float longueur = std::sqrt(1 / facteur);
    if (longueur > 0.0f) {
        rect.x += -1 / longueur * SPEED * secondes;
    }
    if (rect.x < -rect.w) rect.x = rect.w - 1;

    //if (rect.x > rect.w) rect.x = -rect.w + 1;
}