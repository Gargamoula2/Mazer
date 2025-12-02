#include "Maze.hpp"
#include <filesystem>
void Maze::loadFromFile()
{
	std::cout << "DEBUG: tentative d'ouverture de \"" << filename << "\" dans " 
          << std::filesystem::current_path() << std::endl;

    std::ifstream file(filename);
    if (!file)
    {
        std::cerr << "Erreur : impossible d'ouvrir " << filename << std::endl;
        return;
    }

    grid.clear();
    std::string line;
    while (std::getline(file, line))
    {
        grid.push_back(std::vector<char>(line.begin(), line.end()));
    }
}

void Maze::setHeight()
{
    height = grid.size();
}

void Maze::setWidth()
{
    if (!grid.empty())
        width = grid[0].size();
    else
        width = 0;
}

void Maze::display() const
{    
    for (int y = 0; y < height; y++)
    {
        for (int x = 0; x < width; x++)
        {
            std::cout << grid[y][x];
        }
        std::cout << std::endl;
    }
}

bool Maze::isWall(int x, int y)
{
    if (grid[y][x] == WALL)
        return true;
    return false;
}

std::pair<int, int> Maze::findEntrance()
{
    for (int y = 0; y < height; y++)
    {
        for (int x = 0; x < width; x++)
        {
            if (grid[y][x] == START)
            {
                entrance = {x, y};
                return {x, y}; // coordonnées trouvées
            }
        }
    }
    return {-1, -1}; // pas trouvé
}

std::pair<int, int> Maze::findExit()
{
    for (int y = 0; y < height; y++)
    {
        for (int x = 0; x < width; x++)
        {
            if (grid[y][x] == END)
            {
                exit = {x, y};
                return {x, y}; // coordonnées trouvées
            }
        }
    }
    return {-1, -1}; // pas trouvé
}

bool Maze::solverDFS(int x, int y, std::vector<std::vector<bool>> &visited)
{
    if (x < 0 || x >= width || y < 0 || y >= height)
        return false;
    if (isWall(x, y) || visited[y][x])
        return false;

    visited[y][x] = true;

    char original = getCell(x, y);
    if (original != START && original != END)
        setCell(x, y, '.');
        
    display();

    if (original == END)
        return true;

    if (solverDFS(x + 1, y, visited)) { setCell(x, y, '*'); return true; }
    if (solverDFS(x - 1, y, visited)) { setCell(x, y, '*'); return true; }
    if (solverDFS(x, y + 1, visited)) { setCell(x, y, '*'); return true; }
    if (solverDFS(x, y - 1, visited)) { setCell(x, y, '*'); return true; }

    // Revenir en arrière si aucun chemin
    if (original != START && original != END)
        setCell(x, y, original);

    return false;
}
