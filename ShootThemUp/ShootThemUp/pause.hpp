#pragma once
#include <SDL3/SDL.h>
#include <SDL3_image/SDL_image.h>


class Pause {

	bool isPaused = false;

public:

	bool IsPaused();
	void SetPaused(bool value);
};