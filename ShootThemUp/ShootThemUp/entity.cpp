#include "entity.h"

SDL_FRect Entity::GetForm()
{
    return form;
}

void Entity::SetHealth(int newHealth)
{
    health = newHealth;
}

int Entity::GetHealth()
{
    return health;
}

bool Entity::LoseHealth()
{
    health--;
    if (health == 0)
    {
        return true;
    }
    return false;
}

void Entity::SetSize(float width, float height)
{
    form.w = width;
    form.h = height;
}

void Entity::GetSize(float* width, float* height)
{
    width = &form.w;
    height = &form.h;
}

void Entity::SetPos(float x, float y)
{
    form.x = x;
    form.y = y;
}

void Entity::GetPos(float* x, float* y)
{
    x = &form.x;
    y = &form.y;
}

void Entity::SetSpeed(float newSpeed)
{
    speed = newSpeed;
}

float Entity::GetSpeed()
{
    return speed;
}

void Entity::SetTime(float newTime)
{
    time = newTime;
}

float Entity::GetTime()
{
    return time;
}

void Entity::SetTexture(SDL_Texture* newTexture)
{
    texture = newTexture;
}

SDL_Texture Entity::GetTexture()
{
    return *texture;
}

/*===========================================================================================*/