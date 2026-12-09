#include <fstream>
#include <string>
#include <sstream>

#include "levelManager.hpp"
#include "display.hpp"
#include "crawler.h"
#include "balloon.h"

void LevelManager::NextLevel()
{
	level++;
}

void LevelManager::AddElementDecor(Decors element)
{
	elements.push_back(element);
}

std::vector<Decors>& LevelManager::GetElementsDecors()
{
	return elements;
}

void LevelManager::ClearElementsDecor()
{
	elements.clear();
}

std::vector<Enemy*>& LevelManager::GetEnemies()
{
	return level_enemies;
}

std::vector<Enemy*>& LevelManager::GetCurrentEnemies()
{
	return current_enemies;
}

void LevelManager::AddEnemy(Enemy* enemy)
{
	level_enemies.push_back(enemy);
}

void LevelManager::AddCurrentEnemy(Enemy* enemy)
{
	current_enemies.push_back(enemy);
}

void LevelManager::EraseEnemy(int indice)
{
	level_enemies.erase(level_enemies.begin() + indice);
}

int LevelManager::GetLevel()
{
	return level;
}

int LevelManager::GetLevelFile(SDL_Window* window, SDL_Renderer* renderer)
{
	if (level == 0)
	{
		Decors play = { { 0, 0 , 1000.0f, 700.0f }, LoadTexture(renderer, "play.jpg")};
		if (!play.texture) {
			SDL_DestroyRenderer(renderer);
			SDL_DestroyWindow(window);
			SDL_Quit();
			return 1;
		}
		AddElementDecor(play);
	}
	if (level == 1)
	{
		Decors ciel = { { 0, 0 , 1000.0f, 700.0f }, LoadTexture(renderer, "ciel.png"), 0.30f };
		if (!ciel.texture) {
			SDL_DestroyRenderer(renderer);
			SDL_DestroyWindow(window);
			SDL_Quit();
			return 1;
		}
		AddElementDecor(ciel);

		Decors ciel2 = { { 1000.0f, 0 , 1000.0f, 700.0f }, LoadTexture(renderer, "ciel.png"), 0.30f };
		if (!ciel2.texture) {
			SDL_DestroyRenderer(renderer);
			SDL_DestroyWindow(window);
			SDL_Quit();
			return 1;
		}
		AddElementDecor(ciel2);

		Decors toit = { { 0, 300.0f , 1000.0f, 300.0f }, LoadTexture(renderer, "toit.jpg"), 1.0f };
		if (!toit.texture) {
			SDL_DestroyRenderer(renderer);
			SDL_DestroyWindow(window);
			SDL_Quit();
			return 1;
		}
		AddElementDecor(toit);

		Decors toit2 = { { 1000.0f, 300.0f, 1000.0f, 300.0f }, LoadTexture(renderer, "toit.jpg"), 1.0f };
		if (!toit2.texture) {
			SDL_DestroyRenderer(renderer);
			SDL_DestroyWindow(window);
			SDL_Quit();
			return 1;
		}
		AddElementDecor(toit2);


		std::ifstream file;
		file.open("levels\\level1.txt", std::ios::binary);

		if (!file.is_open())
		{
			std::cout << "File not opened" << std::endl;
			return 1;
		}

		std::string line;
		std::vector<std::string> lines;

		while (std::getline(file, line))
		{
			lines.push_back(line);
		}

		for (int i = 0; i < lines.size(); i++)
		{
			std::cout << lines[i] << std::endl;
			std::string temp;
			std::stringstream file_line = static_cast<std::stringstream>(lines[i]);

			int counter = 0;
			while (std::getline(file_line, temp, ' ')) // recup les deux infos avec le delim ' ', how ?
			{
				if (counter == 0)
				{
					
					if (temp == "0")
					{
						level_enemies.push_back(new Balloon);

						SDL_Texture* texture = LoadTexture(renderer, "ballon.png");
						if (!texture) {
							SDL_DestroyRenderer(renderer);
							SDL_DestroyWindow(window);
							SDL_Quit();
							return 1;
						};
						level_enemies[i]->SetTexture(texture);
					}
					if (temp == "1")
					{
						level_enemies.push_back(new Crawler);

						SDL_Texture* texture = LoadTexture(renderer, "crawler.png");
						if (!texture) {
							SDL_DestroyRenderer(renderer);
							SDL_DestroyWindow(window);
							SDL_Quit();
							return 1;
						};
						level_enemies[i]->SetTexture(texture);
					}
					counter++;
				}

				if (counter == 1)
				{
					float time = std::stof(temp);
					level_enemies[i]->SetTime(static_cast<float>(time));
					counter = 0;
				}
			}
		}
		file.close();
	}

	if (level == 2)
	{
		Decors test = { { 0, 0 , 1000.0f, 700.0f }, LoadTexture(renderer, "air-ship.png") };
		if (!test.texture) {
			SDL_DestroyRenderer(renderer);
			SDL_DestroyWindow(window);
			SDL_Quit();
			return 1;
		}
		AddElementDecor(test);
	}

	return 0;
}