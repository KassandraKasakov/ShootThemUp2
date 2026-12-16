#pragma once
#include "entity.h"

class Player : public Entity
{
private:
	int score = 0;
	int delay = 0;
public:
	Player();

	/// <param name="dt">The time between two frames</param>
	/// <param name="now">The time since the start of the game</param>
	/// <param name="player">The SDL_FRect of the player</param>
	/// <param name="shoot">A boolean that will we written to tell when the entity fires. NOT USED BUT OBLIGATORY</param>
	void Move(const float dt, const float now, SDL_FRect player, bool& shoot, int current) override;
	/// <summary>
	/// Set the shooting direction of the player (Apply it directly to the variables)
	/// </summary>
	/// <param name="dx">The x-direction</param>
	/// <param name="dy">The y-direction</param>
	void Shoot(int& dx, int& dy);

	/// <returns>True when the player can shoot, false otherwise</returns>
	bool DelayGestion();

	int GetScore();
	/// <summary>
	/// Add score to the current player score
	/// </summary>
	void Addscore(int bonusScore);
};

