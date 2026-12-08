#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include "Player.h"
#include "Board.h"

const int ALLOWED_PLAYERS = 2;

int readInt(const std::string& prompt) {
    while (true) {
        std::cout << prompt;
        std::string line;
        if (!std::getline(std::cin, line)) {
            return 0;
        }
        std::stringstream ss(line);
        int value;
        char rest;
        if (ss >> value && !(ss >> rest)) {
            return value;
        }
        std::cout << "Ungueltige Eingabe. Bitte eine Zahl eingeben.\n";
    }
}

std::string readName(const std::string& prompt) {
    while (true) {
        std::cout << prompt;
        std::string name;
        std::getline(std::cin, name);
        size_t start = name.find_first_not_of(" \t");
        if (start != std::string::npos) {
            size_t end = name.find_last_not_of(" \t");
            return name.substr(start, end - start + 1);
        }
        std::cout << "Der Name darf nicht leer sein.\n";
    }
}

void showMenu() {
    std::cout << "\n========================================\n";
    std::cout << " VIER GEWINNT - HAUPTMENUE\n";
    std::cout << "========================================\n";
    std::cout << "1 Neues Spiel starten\n";
    std::cout << "2 Anzahl der Spieler festlegen\n";
    std::cout << "3 Spielernamen eingeben\n";
    std::cout << "4 Spiel speichern\n";
    std::cout << "5 Spiel laden\n";
    std::cout << "6 Highscore anzeigen\n";
    std::cout << "0 Programm beenden\n";
    std::cout << "----------------------------------------\n";
}

void setPlayerCount(int& playerCount) {
    while (true) {
        int count = readInt("Spieleranzahl (aktuell nur " + std::to_string(ALLOWED_PLAYERS) + "): ");
        if (count == ALLOWED_PLAYERS) {
            playerCount = count;
            return;
        }
        std::cout << "Aktuell sind nur " << ALLOWED_PLAYERS << " Spieler moeglich.\n";
    }
}

void enterNames(std::vector<Player>& players, int playerCount) {
    const char symbols[] = {'X', 'O', '#', '@'};
    players.clear();
    for (int i = 0; i < playerCount; i++) {
        std::string name = readName("Name von Spieler " + std::to_string(i + 1) + ": ");
        players.push_back(Player(name, symbols[i]));
    }
}

void playGame(std::vector<Player>& players, int playerCount) {
    Board board(playerCount);
    int current = 0;

    while (!board.isFull()) {
        board.display();
        Player& player = players[current];
        std::cout << player.getName() << " (" << player.getSymbol() << ") ist am Zug.\n";

        int column = readInt("Spalte 1-" + std::to_string(board.getColumns()) + " (0 = Spiel abbrechen): ");
        if (column == 0) {
            std::cout << "Spiel abgebrochen.\n";
            return;
        }
        if (!board.isColumnValid(column - 1)) {
            std::cout << "Diese Spalte gibt es nicht.\n";
            continue;
        }
        if (!board.placeToken(column - 1, player.getSymbol())) {
            std::cout << "Diese Spalte ist voll. Bitte eine andere waehlen.\n";
            continue;
        }
        current = (current + 1) % playerCount;
    }

    board.display();
    std::cout << "Das Spielfeld ist voll.\n";
}

int main() {
    int playerCount = 0;
    std::vector<Player> players;
    bool running = true;

    while (running) {
        showMenu();
        int choice = readInt("Bitte Auswahl eingeben: ");

        switch (choice) {
            case 1:
                if (playerCount == 0) {
                    setPlayerCount(playerCount);
                }
                if (players.empty()) {
                    enterNames(players, playerCount);
                }
                playGame(players, playerCount);
                break;
            case 2:
                setPlayerCount(playerCount);
                players.clear();
                break;
            case 3:
                if (playerCount == 0) {
                    setPlayerCount(playerCount);
                }
                enterNames(players, playerCount);
                break;
            case 4:
            case 5:
            case 6:
                std::cout << "Diese Funktion kommt in einem spaeteren Meilenstein.\n";
                break;
            case 0:
                running = false;
                break;
            default:
                std::cout << "Bitte eine Zahl von 0 bis 6 eingeben.\n";
        }
    }

    std::cout << "Programm beendet.\n";
    return 0;
}
