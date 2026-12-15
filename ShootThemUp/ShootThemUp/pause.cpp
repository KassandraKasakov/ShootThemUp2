#include "pause.hpp"

void Pause::SaveAll(Game& game, LevelManager& level, Player player)
{
	player = game.player;
	nb_level = level.GetLevel();
	decors_elmts = level.GetElementsDecors();
	level_enemies = level.GetEnemies();
	current_enemies = game.GetCurrentEnemies();
	projectiles = game.projectiles;
}

void Pause::ReturnAll(Game& game, LevelManager& level, Player& player)
{
	game.player = player;
	level.SetLevel(nb_level);
	
	level.ClearElementsDecor();
	for (int i = 0; i < decors_elmts.size(); i++)
	{
		level.AddElmtDecor(decors_elmts[i]);
	}

	level.ClearEnemies();
	for (int i = 0; i < level_enemies.size(); i++)
	{
		level.AddEnemy(level_enemies[i]);
	}

	game.ClearCurrentEnemy();
	for (int i = 0; i < current_enemies.size(); i++)
	{
		game.AddCurrentEnemy(current_enemies[i]);
	}

	game.projectiles.clear();
	for (int i = 0; i < projectiles.size(); i++)
	{
		game.projectiles.push_back(projectiles[i]);
	}
}