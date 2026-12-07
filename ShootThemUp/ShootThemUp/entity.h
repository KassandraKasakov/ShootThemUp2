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
public:
	/// <returns> the SDL_FRect of the entity</returns>
	SDL_FRect GetForm();

	int GetHealth();
	void SetHealth(int newHealth);

	void SetSize(float width, float height);
	void GetSize(float* width, float* height);

	void SetPos(float x, float y);
	void GetPos(float* x, float* y);

	void SetTexture(SDL_Texture* newTexture);
	SDL_Texture GetTexture();

	/// <summary>
	/// Move the entity
	/// </summary>
	/// <param name="dt">The time between 2 frames</param>
	/// <returns> Nothing</returns>
	virtual void Move(const float dt) = 0;
};

