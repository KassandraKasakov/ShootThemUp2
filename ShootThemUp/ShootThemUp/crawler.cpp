#include "crawler.h"
#include <cmath>
#include <algorithm>

Crawler::Crawler()
{
	SetSpeed(240.0f);
}

void Crawler::Move(const float dt, SDL_FRect player)
{
	SDL_FRect crawler = GetForm();

	// Calculate the new position
	crawler.x += GetSpeed() * dt;
	
	// Clamp the crawler in the bounding box
	crawler.x = std::clamp(crawler.x, -crawler.w, 1000 + crawler.w);

	SetPos(crawler.x, crawler.y);
}
