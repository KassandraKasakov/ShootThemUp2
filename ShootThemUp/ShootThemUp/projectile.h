#pragma once
#include "enemy.h"
#include <vector>

class Projectile : public Entity
{
private:
	int dx = 0;
	int dy = 0;
	bool isAlly = false;
	bool isBomb = false;
	bool isFalling = true;
public:
	Projectile(int newDX, int newDY, SDL_FRect entity);

	/// <summary>
	/// Set the team of the projectile
	/// </summary>
	/// <param name="ally">True for player, False for enemy</param>
	void SetTeam(bool ally);
	void SetBomb(bool bomb);

	void Move(const float dt, const float now, SDL_FRect player) override;

	void MoveBullet(const float dt, const float now, SDL_FRect player);
	void MoveBomb(const float dt, const float now, SDL_FRect player);

	void BombExplode();

	bool IsOutsideMap();

	/// <summary>
	/// Get if the bullet is in contact with an entity.
	/// </summary>
	/// <param name="enemies">The vector of enemies</param>
	/// <returns>True if an enemy has been removed</returns>
	bool Contact(std::vector<Enemy*>& enemies);
};

