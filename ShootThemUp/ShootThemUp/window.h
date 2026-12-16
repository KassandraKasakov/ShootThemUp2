#pragma once
#include "enemy.h"

class Window : public Enemy
{
private:
	float shootTimer = 3.0f;
public:
	Window();

	/// <param name="dt">The time between two frames</param>
	/// <param name="now">The time since the start of the game</param>
	/// <param name="player">The SDL_FRect of the player</param>
	/// <param name="shoot">A boolean that will we written to tell when the entity fires</param>
	void Move(const float dt, const float now, SDL_FRect player, bool& shoot, int current) override;

	/// <returns>True if out of map, false otherwise</returns>
	virtual bool IsOutsideMap() override;
};

