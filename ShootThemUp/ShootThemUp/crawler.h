#pragma once
#include "enemy.h"
#include "player.h"

class Crawler : public Enemy
{
private:
	int dx = 0;
	int delay = 0;
public:
	Crawler();

	/// <param name="dt">The time between two frames</param>
	/// <param name="now">The time since the start of the game</param>
	/// <param name="player">The SDL_FRect of the player</param>
	/// <param name="shoot">A boolean that will we written to tell when the entity fires. NOT USED BUT OBLIGATORY</param>
	void Move(const float dt, const float now, SDL_FRect player, bool& shoot, int current) override;

	/// <returns>True if out of map, false otherwise</returns>
	virtual bool IsOutsideMap() override;

	/// <returns>True when the crawler can attack, false otherwise</returns>
	bool DelayGestion();

	/// <summary>
	/// Deal damage to the player
	/// </summary>
	virtual void Attack(Player& player) override;
};

