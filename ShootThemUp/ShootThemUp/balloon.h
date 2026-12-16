#pragma once
#include "enemy.h"

class Balloon : public Enemy
{
private:
	bool isEngaged = false;
	int bombsWaiting = 3;
	float bombTimer = 0.0f;
	float bombTimer_max = 0.0f;
public:
	Balloon();

	/// <param name="dt">The time between two frames</param>
	/// <param name="now">The time since the start of the game</param>
	/// <param name="player">The SDL_FRect of the player</param>
	/// <param name="shoot">A boolean that will we written to tell when the entity fires</param>
	void Move(const float dt, const float now, SDL_FRect player, bool& shoot, int current) override;

	/// <returns>True if out of map, false otherwise</returns>
	virtual bool IsOutsideMap() override;
};

