#include <fstream>
#include <string>
#include <sstream>
#include <string>

#include "levelManager.hpp"
#include "display.hpp"
#include "crawler.h"
#include "balloon.h"
#include "utilities.h"
#include "window.h"
#include "m_moneypoly.h"

void LevelManager::NextLevel()
{
	level++;
}

void LevelManager::AddElmtDecor(Decors* element)
{
	decors_elmts.push_back(element);
}

std::vector<Decors*>& LevelManager::GetElementsDecors()
{
	return decors_elmts;
}

void LevelManager::ClearElementsDecor()
{
	decors_elmts.clear();
}

std::vector<Enemy*>& LevelManager::GetEnemies()
{
	return level_enemies;
}


void LevelManager::AddEnemy(Enemy* enemy)
{
	level_enemies.push_back(enemy);
}

void LevelManager::EraseEnemy(int indice)
{
	level_enemies.erase(level_enemies.begin() + indice);
}

void LevelManager::ClearEnemies()
{
	if (level_enemies.size() > 0)
	{
		for (int i = level_enemies.size(); i >= 0; i--)
		{
			EraseEnemy(i);
		}
	}
}

int LevelManager::GetLevel()
{
	return level;
}

bool LevelManager::ReadFile(SDL_Window* window, SDL_Renderer* renderer, std::ifstream& file)
{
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
				SDL_Texture* texture = NULL;
				if (temp == "0")
				{
					level_enemies.push_back(new Balloon);
					texture = LoadTexture(renderer, "balloon.png");
					if (!texture) {
						SDL_DestroyRenderer(renderer);
						SDL_DestroyWindow(window);
						SDL_Quit();
						return false;
					};
					level_enemies[i]->SetTexture(texture);
				}
				if (temp == "1")
				{
					level_enemies.push_back(new Crawler);
					texture = LoadTexture(renderer, "crawler.png");
					if (!texture) {
						SDL_DestroyRenderer(renderer);
						SDL_DestroyWindow(window);
						SDL_Quit();
						return false;
					};
					level_enemies[i]->SetTexture(texture);
				}
				if (temp == "2")
				{
					level_enemies.push_back(new Window);
					texture = LoadTexture(renderer, "window.png");
					if (!texture) {
						SDL_DestroyRenderer(renderer);
						SDL_DestroyWindow(window);
						SDL_Quit();
						return false;
					};
					level_enemies[i]->SetTexture(texture);
				}

				//level_enemies[i]->SetTexture(texture);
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
	//std::cout << "Ennemis charges : " << level_enemies.size() << std::endl;
	return true;
}

bool LevelManager::GetLevelFile(SDL_Window* window, SDL_Renderer* renderer)
{
	if (level == 0)
	{
		std::vector<SDL_FRect> rects = { { 0, 0 , WINDOW_WIDTH, WINDOW_HEIGHT }};
		std::vector<std::string> paths = {"menu.png"};
		for (int i = 0; i < paths.size(); i++)
		{
			Decors* elmt = new Static_Decors;
			elmt->SetRect(rects[i]);
			const char* path = paths[i].c_str();
			elmt->SetTexture(LoadTexture(renderer, path));
			if (!elmt->GetTexture()) {
				SDL_DestroyRenderer(renderer);
				SDL_DestroyWindow(window);
				SDL_Quit();
				return false;
			}
			AddElmtDecor(elmt);
		}
	}
	if (level == 1)
	{
		std::vector<SDL_FRect> rects = { { 0, 0 , 1500.0f, 500.0f }, { 1500.0f, 0 , 1500.0f, 500.0f },  { 0, 300.0f , 1300.0f, 300.0f }, { 1300.0f, 300.0f, 1300.0f, 300.0f }};
		std::vector<std::string> paths = { "cime.png", "cime.png", "toit.png", "toit.png"};
		std::vector<float> factors = { 0.5f, 0.5f, 1.0f, 1.0f};

		for (int i = 0; i < paths.size(); i++)
		{
			Decors* elmt = new Moving_Decors;
			elmt->SetRect(rects[i]);
			dynamic_cast<Moving_Decors*>(elmt)->SetFactor(factors[i]);
			const char* path = paths[i].c_str();
			elmt->SetTexture(LoadTexture(renderer, path));
			if (!elmt->GetTexture()) {
				SDL_DestroyRenderer(renderer);
				SDL_DestroyWindow(window);
				SDL_Quit();
				return false;
			}
			AddElmtDecor(elmt);
		}

		std::ifstream file;
		file.open("levels\\level1.txt", std::ios::binary);


		if (!file.is_open())
		{
			std::cout << "File not opened" << std::endl;
			return false;
		}

		if (!ReadFile(window, renderer, file));
		file.close();
	}

	if (level == 2)
	{
		std::vector<SDL_FRect> rects = { { 0, 0 , 1500.0f, 500.0f }, { 1500.0f, 0 , 1500.0f, 500.0f }, {0, 300.0f , 1300.0f, 300.0f}, {1300.0f, 300.0f , 1300.0f, 300.0f}, };
		std::vector<std::string> paths = { "cime.png", "cime.png" , "air-ship.png", "air-ship.png" };
		for (int i = 0; i < paths.size(); i++)
		{
			Decors* elmt = new Moving_Decors;
			elmt->SetRect(rects[i]);
			const char* path = paths[i].c_str();
			elmt->SetTexture(LoadTexture(renderer, path));
			if (!elmt->GetTexture()) {
				SDL_DestroyRenderer(renderer);
				SDL_DestroyWindow(window);
				SDL_Quit();
				return false;
			}
			AddElmtDecor(elmt);
		}

		std::ifstream file;
		file.open("levels\\level2.txt", std::ios::binary);

		if (!file.is_open())
		{
			std::cout << "File not opened" << std::endl;
			return false;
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
					SDL_Texture* texture = NULL;
					if (temp == "0")
					{
						level_enemies.push_back(new Balloon);
						texture = LoadTexture(renderer, "balloon.png");
						if (!texture) {
							SDL_DestroyRenderer(renderer);
							SDL_DestroyWindow(window);
							SDL_Quit();
							return false;
						};
						level_enemies[i]->SetTexture(texture);
					}
					if (temp == "1")
					{
						level_enemies.push_back(new Crawler);
						texture = LoadTexture(renderer, "crawler.png");
						if (!texture) {
							SDL_DestroyRenderer(renderer);
							SDL_DestroyWindow(window);
							SDL_Quit();
							return false;
						};
						level_enemies[i]->SetTexture(texture);
					}
					if (temp == "2")
					{
						level_enemies.push_back(new Window);
						texture = LoadTexture(renderer, "window.png");
						if (!texture) {
							SDL_DestroyRenderer(renderer);
							SDL_DestroyWindow(window);
							SDL_Quit();
							return false;
						};
						level_enemies[i]->SetTexture(texture);
					}
					if (temp == "3")
					{
						level_enemies.push_back(new Mr_Moneypoly);
						texture = LoadTexture(renderer, "boss.png");
						if (!texture) {
							SDL_DestroyRenderer(renderer);
							SDL_DestroyWindow(window);
							SDL_Quit();
							return false;
						};
						level_enemies[i]->SetTexture(texture);
					}

					//level_enemies[i]->SetTexture(texture);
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
		//std::cout << "Ennemis charges : " << level_enemies.size() << std::endl;
		file.close();
	}
	return true;
}