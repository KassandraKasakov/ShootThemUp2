#include "player.h"
#include <cmath>
#include <algorithm>

Player::Player()
{
	SetSize(50.0f, 100.0f);
	SetPos(475.0f, 325.0f);
}

const float Player::GetSpeed()
{
	return speed;
}

/*===========================================================================================*/

void Player::Move(const float dt)
{
	// Get dx and dy with keyboard inpuuts
	const bool* keys = SDL_GetKeyboardState(nullptr);
	int dx = keys[SDL_SCANCODE_D] - keys[SDL_SCANCODE_A];
	int dy = keys[SDL_SCANCODE_S] - keys[SDL_SCANCODE_W];

	SDL_FRect player = GetForm();

	// Calculate the new position
	const float length = static_cast<float>(std::sqrt(dx * dx + dy * dy));
	if (length > 0.0f) {
		player.x += dx / length * speed * dt;
		player.y += dy / length * speed * dt;
	}
	// Clamp the player in the bounding box
	player.x = std::clamp(player.x, 0.0f, 1000 - player.w);
	player.y = std::clamp(player.y, 0.0f, 700 - player.h);

	SetPos(player.x, player.y);
}
