#include "window.h"
#include "utilities.h"
#include <cmath>
#include <algorithm>

Window::Window()
{
	SetType("Window");
	SetSize(200.0f, 200.0f);
	SetPos(static_cast<float>(WINDOW_WIDTH), WINDOW_HEIGHT - 202.0f);
	SetSpeed(0.0f);
	SetHealth(4);
	SetKillScore(50);
}

void Window::Move(const float dt, const float now, SDL_FRect player, bool& shoot, int current)
{
	SDL_FRect window = GetForm();

	// Calculate the new position
	window.x -= SPEED * dt;

	// Clamp the window in the bounding box
	window.x = std::clamp(window.x, -window.w, WINDOW_WIDTH + window.w);

	SetPos(window.x, window.y);

	// Shoot timer system
	shootTimer -= dt;
	if (shootTimer < 0)
	{
		shootTimer = 3.0f;
		shoot = true;
	}
}

bool Window::IsOutsideMap()
{
	SDL_FRect window = GetForm();

	if (window.x == -window.w)
	{
		return true;
	}
	return false;
}