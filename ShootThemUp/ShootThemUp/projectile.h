#pragma once
#include "enemy.h"
#include "player.h"
#include <vector>

class Projectile : public Entity
{
private:
	float dx = 0;
	float dy = 0;
	bool isAlly = false;
	bool isBomb = false;
	bool isCoin = false;
	bool isFalling = true;
public:
	Projectile(float newDX, float newDY, SDL_FRect entity);

	/// <summary>
	/// Setdx and dy to the variables
	/// </summary>
	/// <param name="player">The player</param>
	/// <param name="dx">The x-direction</param>
	/// <param name="dy">The y-direction</param>
	void GetDxDy(float& pDx, float& pDy);

	/// <param name="ally">True for player, False for enemy</param>
	void SetTeam(bool ally);
	/// <returns>True if it's a player projectile, false otherwise</returns>
	bool GetTeam();
	/// <param name="bomb">True if it is a bomb, False if not</param>
	void SetBomb(bool bomb);
	/// <returns>True if it's a bomb, false otherwise</returns>
	bool GetBomb();
	/// <param name="bomb">True if it is falling, False if not</param>
	void SetFall(bool fall);
	/// <returns>True if it is falling, false otherwise</returns>
	bool GetFall();
	/// <param name="bomb">True if it is falling, False if not</param>
	void SetCoin(bool coin);
	/// <returns>True if it is falling, false otherwise</returns>
	bool GetCoin();

	/// <summary>
	/// Change the detonator time, and explode if this time is up. Checks also if the player is in the explosion range and damage it
	/// </summary>
	/// <param name="dt">The time between two frames</param>
	/// <param name="player">The player</param>
	/// <returns>True if the bomb exploded, false otherwise</returns>
	virtual bool BombExplode(const float dt, Player& player, SDL_FRect& explosionZone);

	/// <returns>True if out of map, false otherwise</returns>
	virtual bool IsOutsideMap();

	/// <summary>
	/// Get if the bullet is in contact with an entity.
	/// </summary>
	/// <param name="enemies">The vector of enemies</param>
	/// <param name="player">The player</param>
	/// <returns>True if an enemy has been removed</returns>
	virtual bool Contact(std::vector<Enemy*>& enemies, Player& player);

};

