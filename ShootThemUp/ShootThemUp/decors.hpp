#pragma once
#include <SDL3/SDL.h>


struct Decors
{
	SDL_FRect rect = { 0, 0, 0, 0 };
	SDL_Texture* texture;

	float facteur = 0;

	float vitesse = 200.0f;

	/// <summary>
	/// Move the decor to the left, always, because it's a shoot them up
	/// </summary>
	/// <param name="secondes"></param>
	void Move(float secondes);
};