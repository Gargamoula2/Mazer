#include "Maze.hpp"
#include <iostream>
#include <thread>
#include <chrono>

Maze::Maze()
{
    filename = "undefined";
    height = 0;
    width = 0;
    entrance = {-1, -1};
    exit = {-1, -1};
    grid.clear();
}

void Maze::choix_fichier()
{
    std::cout << "Entrez le nom du fichier (avec l'extension .txt) : ";
    std::cin >> filename;
    filename = "./" + filename; // 🔥 ajoute le chemin courant
}

void Maze::menu_choix()
{
    int choix = 0;
    while (true)
    {
        std::cout << "\n=== Solveur de labyrinthe ===\n";
        if (getFile() == "undefined")
            std::cout << "1. Charger un labyrinthe depuis un fichier\n";
        else
            std::cout << "1. Changer de fichier (actuel : " << getFile() << ")\n";
        std::cout << "2. Résoudre le labyrinthe\n";
        std::cout << "3. Afficher le labyrinthe\n";
        std::cout << "4. Quitter\n";
        std::cout << "Votre choix : ";
        std::cin >> choix;

        if ((choix == 2 || choix == 3) && getFile() == "undefined")
        {
            std::cout << "Erreur : aucun fichier chargé.\n";
            continue;
        }

        switch (choix)
        {
        case 1:
            choix_fichier();
            loadFromFile();
            setHeight();
            setWidth();
            findEntrance();
            findExit();
            break;
        case 2:
        {
            auto e = getEntrance();
            auto s = getExit();
            if (e.first == -1 || s.first == -1)
            {
                std::cout << "Erreur : entrée ou sortie manquante.\n";
                break;
            }
            std::vector<std::vector<bool>> visited(getHeight(), std::vector<bool>(getWidth(), false));
            std::cout << "Début de la résolution...\n";
            bool solved = solverDFS(e.first, e.second, visited);
            std::cout << (solved ? "Labyrinthe résolu !\n" : "Aucune solution trouvée.\n");
            break;
        }
        case 3:
            display();
            break;
        case 4:
            std::exit(0);
        default:
            std::cout << "Choix invalide.\n";
        }
    }
}

int main()
{
    Maze maze;

    maze.menu_choix();
    return 0;
}
