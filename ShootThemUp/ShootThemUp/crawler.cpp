#include "crawler.h"
#include "utilities.h"
#include <cmath>
#include <algorithm>
#include <iostream>

Crawler::Crawler()
{
	int row = SDL_rand(3);

	SetType("Crawler");
	SetSize(150.0f, 150.0f);
	SetPos(static_cast<float>(WINDOW_WIDTH), (row * 100.0f) + 210);
	SetSpeed(10.0f);
	SetHealth(6);
}

void Crawler::Move(const float dt, const float now, SDL_FRect player, bool& shoot)
{
	SDL_FRect crawler = GetForm();

	// Calculate the new position
	crawler.x -= GetSpeed() * dt;

	crawler.x -= SPEED * dt;
	
	// Clamp the crawler in the bounding box
	crawler.x = std::clamp(crawler.x, -crawler.w, WINDOW_WIDTH + crawler.w);

	SetPos(crawler.x, crawler.y);
}

bool Crawler::IsOutsideMap()
{
	SDL_FRect crawler = GetForm();

	if (crawler.x == -crawler.w)
	{
		return true;
	}
	return false;
}

bool Crawler::DelayGestion()
{
	if (delay == 32)
	{
		delay = 0;
		return true;
	}
	delay++;
	return false;
}

void Crawler::CrawlerAttack(Player& player)
{
	if (DelayGestion())
	{
		SDL_FRect crawler = GetForm();
		SDL_FRect playerRect = player.GetForm();

		if (SDL_HasRectIntersectionFloat(&crawler, &playerRect))
		{
			player.LoseHealth();
		}
		std::cout << player.GetHealth() << std::endl;
	}
}
