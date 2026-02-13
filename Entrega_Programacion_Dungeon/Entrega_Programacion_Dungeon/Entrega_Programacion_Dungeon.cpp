#include <iostream>
#include "Map_Data.h"
#include "Player_Data.h"

void MovePlayer(const Map&, Player&, char);
void LoadItems(const std::string&);
void Interact(Map&, Player&);
bool AllEnemiesDead(const Map&);

void GameLoop(Map& map, Player& p) {
    LoadItems("items.txt");

    while (p.alive) {
        PrintMap(map, p.row, p.col);
        std::cout << p.name << " | Vidas: " << p.lives
            << " | Oro: " << p.gold
            << " | AttackBonus: " << p.attackBonus << "\n";

        std::cout << "[WASD] mover, [G] guardar, [Q] salir\n> ";
        char in;
        std::cin >> in;

        if (in == 'Q' || in == 'q') break;

        if (in == 'G' || in == 'g') {
            SaveGame("partida.dat", p);
            continue;
        }

        MovePlayer(map, p, in);
        Interact(map, p);

        if (!p.alive) break;
        if (AllEnemiesDead(map)) {
            PrintMap(map, p.row, p.col);
            std::cout << "Has derrotado a todos los enemigos. VICTORIA!\n";
            break;
        }
    }
}

int main() {
    int op;
    do {
        std::cout << "1. Nova partida\n2. Carregar partida\n3. Tancar el programa\n> ";
        std::cin >> op;

        if (op == 1) {
            Map map;
            int sr, sc;
            if (!LoadMap("Dungeon.txt", map, sr, sc)) continue;

            Player p{ "", sr, sc, 3, 0, 0.0, true };
            std::cout << "Nom del jugador: ";
            std::cin >> p.name;

            GameLoop(map, p);
        }

        else if (op == 2) {
            Player p;
            if (!LoadGame("partida.dat", p)) continue;

            Map map;
            int sr, sc;
            if (!LoadMap("partida.dat", map, sr, sc)) continue;

            GameLoop(map, p);
        }

    } while (op != 3);

    return 0;
}
