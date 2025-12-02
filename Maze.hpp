#pragma once
#include <fstream>
#include <vector>
#include <string>
#include <iostream>
#include <thread>
#include <chrono>
#include <string>

#define WALL '1'
#define PATH '0'
#define START '2'
#define END '3'

#ifndef MAZE_HPP
#define MAZE_HPP

class Maze
{
private:
    int width;
    int height;
    std::string filename;
    std::vector<std::vector<char>> grid;
    std::pair<int, int> entrance;
    std::pair<int, int> exit;

public:
    Maze();

    void display() const;
    bool isWall(int x, int y);

    int getWidth() { return width; }
    int getHeight() { return height; }
    void setWidth();
    void setHeight();

    char getCell(int x, int y) { return grid[y][x]; }
    void setCell(int x, int y, char value) { grid[y][x] = value; }
    std::pair<int, int> getEntrance() { return entrance; }
    std::pair<int, int> getExit() { return exit; }

    void loadFromFile();

    std::pair<int, int> findEntrance();
    std::pair<int, int> findExit();

    std::string getFile() { return filename; }
    std::string setFile();

    void choix_fichier();
    void menu_choix();

    bool solverDFS(int x, int y, std::vector<std::vector<bool>> &visited);
};
#endif