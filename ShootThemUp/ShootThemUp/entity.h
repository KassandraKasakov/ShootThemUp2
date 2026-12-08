#pragma once
#include <SDL3/SDL_rect.h>
#include <SDL3/SDL_render.h>
#include "utilities.h"

class Entity
{
private:
	SDL_FRect form = { 0, 0, 0, 0 };
	SDL_Texture* texture = NULL;
	int health = 1;
	float speed = 1.0f;
public:
	/// <returns> the SDL_FRect of the entity</returns>
	SDL_FRect GetForm();

	void SetHealth(int newHealth);
	int GetHealth();

	void SetSize(float width, float height);
	void GetSize(float* width, float* height);

	void SetPos(float x, float y);
	void GetPos(float* x, float* y);

	void SetSpeed(float newSpeed);
	float GetSpeed();

	void SetTexture(SDL_Texture* newTexture);
	SDL_Texture GetTexture();

	virtual void Move(const float dt, SDL_FRect player) = 0;
};

