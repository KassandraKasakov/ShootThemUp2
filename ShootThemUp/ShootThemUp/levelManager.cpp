#include <fstream>
#include <string>

#include "levelManager.hpp"
#include "display.hpp"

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

		for (line; std::getline(file, line); )
		{
			std::cout << line << std::endl;
		}



		file.close();
	}

	if (level == 2)
	{
		Decors test = { { 0, 0 , 1000.0f, 700.0f }, LoadTexture(renderer, "mongolfiere.png") };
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