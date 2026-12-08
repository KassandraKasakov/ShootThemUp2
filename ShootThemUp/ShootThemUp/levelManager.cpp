#include <fstream>
#include <string>

#include "levelManager.hpp"
#include "display.hpp"
#include "enemy.h"
#include "crawler.h"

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

int LevelManager::GetLevel()
{
	return level;
}

int LevelManager::GetLevelFile(SDL_Window* window, SDL_Renderer* renderer)
{
	if (level == 1)
	{
		Decors ciel = { { 0, 0 , 1000.0f, 700.0f }, LoadTexture(renderer, "ciel.png"), 0.30 };
		if (!ciel.texture) {
			SDL_DestroyRenderer(renderer);
			SDL_DestroyWindow(window);
			SDL_Quit();
			return 1;
		}
		AddElementDecor(ciel);

		Decors ciel2 = { { 1000.0f, 0 , 1000.0f, 700.0f }, LoadTexture(renderer, "ciel.png"), 0.30 };
		if (!ciel2.texture) {
			SDL_DestroyRenderer(renderer);
			SDL_DestroyWindow(window);
			SDL_Quit();
			return 1;
		}
		AddElementDecor(ciel2);

		Decors toit = { { 0, 300.0f , 1000.0f, 300.0f }, LoadTexture(renderer, "toit.jpg"), 1 };
		if (!toit.texture) {
			SDL_DestroyRenderer(renderer);
			SDL_DestroyWindow(window);
			SDL_Quit();
			return 1;
		}
		AddElementDecor(toit);

		Decors toit2 = { { 1000.0f, 300.0f, 1000.0f, 300.0f }, LoadTexture(renderer, "toit.jpg"), 1 };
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

		std::vector<Enemy*> enemies;

		while (std::getline(file, line))
		{
			/*
			if (line[0] == 0)
			{
				test.push_back(new Balloon());
			}*/
			if (line[0] == 1)
			{
				// Rentre dans enemy, l'enemy avec le sprite et le moment d'apparition
				Crawler test2;

				SDL_Texture* texture = LoadTexture(renderer, "crawler.png");
				if (!texture) {
					SDL_DestroyRenderer(renderer);
					SDL_DestroyWindow(window);
					SDL_Quit();
					return 1;
				}
				test2.SetTexture(texture);

				//float test3 = line[3];0
				//test2.SetTime(test3);
				//enemies.push_back(test2);
			}
			/*
			if (line[0] == 3)
			{
				test.push_back(new Window());
			}*/
		}

		for (line, std::getline(file, line, ' '))
		{

		}

		/*
		for (int i = 0; i < test.size(); i++)
		{
			std::cout << test[i] << std::endl;
		}*/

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
	//// recup le decors / les ennemis et leur time code / 
}