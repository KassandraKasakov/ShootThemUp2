#include "levelManager.hpp"

void LevelManager::NextLevel()
{
	level++;
}

void LevelManager::AddElementDecor(Decors element)
{
	elements.push_back(element);
}

std::vector<Decors> LevelManager::GetElementsDecors()
{
	return elements;
}

void LevelManager::ClearElementsDecor()
{
	elements.clear();
}
