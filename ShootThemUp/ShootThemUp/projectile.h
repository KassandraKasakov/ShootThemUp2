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
	bool isFalling = true;
public:
	Projectile(float newDX, float newDY, SDL_FRect entity);

	/// <summary>
	/// Set the team of the projectile
	/// </summary>
	/// <param name="ally">True for player, False for enemy</param>
	void SetTeam(bool ally);
	/// <returns>True if it's a player projectile, false otherwise</returns>
	bool GetTeam();
	/// <param name="bomb">True if it is a bomb, False if not</param>
	void SetBomb(bool bomb);
	/// <returns>True if it's a bomb, false otherwise</returns>
	bool GetBomb();

	/// <summary>
	/// Call the proper function if it is a bomb or a bullet
	/// </summary>
	/// <param name="dt">The time between two frames</param>
	/// <param name="now">The time since the start of the game</param>
	/// <param name="player">The SDL_FRect of the player</param>
	/// <param name="shoot">A boolean that will we written to tell when the entity fires. NOT USED BUT OBLIGATORY</param>
	void Move(const float dt, const float now, SDL_FRect player, bool& shoot) override;

	/// <summary>
	/// The Move() function for a bullet
	/// </summary>
	void MoveBullet(const float dt, const float now, SDL_FRect player);
	/// <summary>
	/// The Move() function for a bomb
	/// </summary>
	void MoveBomb(const float dt, const float now, SDL_FRect player);

	/// <summary>
	/// Change the detonator time, and explode if this time is up. Checks also if the player is in the explosion range and damage it
	/// </summary>
	/// <param name="dt">The time between two frames</param>
	/// <param name="player">The player</param>
	/// <returns>True if the bomb exploded, false otherwise</returns>
	virtual bool BombExplode(const float dt, Player& player);

	/// <returns>True if out of map, false otherwise</returns>
	bool IsOutsideMap();

	/// <summary>
	/// Get if the bullet is in contact with an entity.
	/// </summary>
	/// <param name="enemies">The vector of enemies</param>
	/// <param name="player">The player</param>
	/// <returns>True if an enemy has been removed</returns>
	virtual bool Contact(std::vector<Enemy*>& enemies, Player& player);

};

