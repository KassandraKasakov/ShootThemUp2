#pragma once
#include "entity.h"
#include "player.h"
#include <string>

class Enemy : public Entity
{
private:
	std::string enemyType = "none";
	int kill_score = 0;
public:
	/// <summary>
	/// Apply the type of the enemy
	/// </summary>
	void SetType(std::string newType);
	/// <returns>The type of the enemy</returns>
	std::string GetType();

	/// <summary>
	/// Apply how many score the enemy gives on kill
	/// </summary>
	void SetKillScore(int score);
	/// <returns>The score the enemy gives on kill</returns>
	int GetKillScore();

	/// <returns>True if out of map, false otherwise</returns>
	virtual bool IsOutsideMap();

	/// <summary>
	/// Apply the relative direction to dx and dy
	/// </summary>
	/// <param name="player">The player</param>
	/// <param name="dx">The x-direction</param>
	/// <param name="dy">The y-direction</param>
	void GetRelativeDir(Player player, float& dx, float& dy);

	virtual void Attack(Player& player);

	virtual void SetDxDy(float newDx, float newDy);
};

