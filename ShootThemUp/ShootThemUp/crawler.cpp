#include "crawler.h"
#include <cmath>
#include <algorithm>

Crawler::Crawler()
{
	int row = SDL_rand(3);

	SetSize(75.0f, 100.0f);
	SetPos(1000.0f, (row * 100.0f) + 150);
	SetSpeed(50.0f);
	SetHealth(2);
}

void Crawler::Move(const float dt, const float now, SDL_FRect player)
{
	SDL_FRect crawler = GetForm();

	// Calculate the new position
	crawler.x -= GetSpeed() * dt;
	
	// Clamp the crawler in the bounding box
	crawler.x = std::clamp(crawler.x, -crawler.w, 1000 + crawler.w);

	SetPos(crawler.x, crawler.y);
}
