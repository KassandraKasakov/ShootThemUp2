#include "player.h"
#include "utilities.h"
#include <cmath>
#include <algorithm>

Player::Player()
{
	SetSize(100.0f, 140.0f);
	SetPos(475.0f, 325.0f);
	SetSpeed(240.0f);
	SetHealth(6);
}

/*===========================================================================================*/

void Player::Move(const float dt, const float now, SDL_FRect player, bool& shoot, int current)
{
	// Get dx and dy with keyboard inpuuts
	const bool* keys = SDL_GetKeyboardState(nullptr);
	int dx = keys[SDL_SCANCODE_D] - keys[SDL_SCANCODE_A];
	int dy = keys[SDL_SCANCODE_S] - keys[SDL_SCANCODE_W];

	player = GetForm();

	// Calculate the new position
	const float length = static_cast<float>(std::sqrt(dx * dx + dy * dy));
	if (length > 0.0f) {
		player.x += dx / length * GetSpeed() * dt;
		player.y += dy / length * GetSpeed() * dt;
	}
	else
	{
		player.x -= SPEED * dt;
	}
	// Clamp the player in the bounding box

	player.x = std::clamp(player.x, 0.0f, WINDOW_WIDTH - player.w);
	player.y = std::clamp(player.y, MIN_PLAYER_Y - player.h, MAX_PLAYER_Y - player.h);

	SetPos(player.x, player.y);
}

void Player::Shoot(int& dx, int& dy)
{
	// Delay gestion for not spamming shots
	if (DelayGestion())
	{
		// Get shoot dx and dy with keyboard inpuuts
		const bool* keys = SDL_GetKeyboardState(nullptr);
		int sDx = keys[SDL_SCANCODE_RIGHT] - keys[SDL_SCANCODE_LEFT];
		int sDy = keys[SDL_SCANCODE_DOWN] - keys[SDL_SCANCODE_UP];

		dx = sDx;
		dy = sDy;

		if ((sDx and sDy) or (sDx xor sDy))
		{
			delay = 32;
		}
	}
}

bool Player::DelayGestion()
{
	if (delay == 0)
	{
		return true;
	}
	delay--;
	if (delay < 0)
	{
		delay = 0;
	}
	return false;
}

int Player::GetScore()
{
	return score;
}

void Player::Addscore(int bonusScore)
{
	score += bonusScore;
}
