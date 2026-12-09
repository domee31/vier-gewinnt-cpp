// Bibliotheken für Ein-/Ausgabe, Zahlen aus Text lesen, Strings und Listen
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
// Eigene Klassen für Spieler und Spielfeld
#include "Player.h"
#include "Board.h"

// Aktuell erlaubte Spieleranzahl (wird bei der Erweiterung auf 3 und 4 Spieler angepasst)
const int ALLOWED_PLAYERS = 2;

// Liest eine ganze Zahl ein und fragt bei ungültiger Eingabe erneut
int readInt(const std::string& prompt) {
    while (true) {
        std::cout << prompt;
        std::string line;
        // Bei Eingabeende (z. B. Strg+Z) wird 0 zurückgegeben, damit das Programm nicht hängt
        if (!std::getline(std::cin, line)) {
            return 0;
        }
        std::stringstream ss(line);
        int value;
        char rest;
        // Gültig nur, wenn eine Zahl gelesen wurde und danach nichts mehr kommt
        if (ss >> value && !(ss >> rest)) {
            return value;
        }
        std::cout << "Ungueltige Eingabe. Bitte eine Zahl eingeben.\n";
    }
}

// Liest einen Namen ein und fragt so lange, bis er nicht leer ist
std::string readName(const std::string& prompt) {
    while (true) {
        std::cout << prompt;
        std::string name;
        std::getline(std::cin, name);
        // Erstes und letztes Zeichen suchen, das kein Leerzeichen oder Tab ist
        size_t start = name.find_first_not_of(" \t");
        if (start != std::string::npos) {
            size_t end = name.find_last_not_of(" \t");
            // Name ohne Leerzeichen am Anfang und Ende zurückgeben
            return name.substr(start, end - start + 1);
        }
        std::cout << "Der Name darf nicht leer sein.\n";
    }
}

// Gibt das Hauptmenü aus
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

// Fragt die Spieleranzahl ab; playerCount wird per Referenz verändert
void setPlayerCount(int& playerCount) {
    while (true) {
        int count = readInt("Spieleranzahl (aktuell nur " + std::to_string(ALLOWED_PLAYERS) + "): ");
        // Nur der erlaubte Wert wird übernommen
        if (count == ALLOWED_PLAYERS) {
            playerCount = count;
            return;
        }
        std::cout << "Aktuell sind nur " << ALLOWED_PLAYERS << " Spieler moeglich.\n";
    }
}

// Fragt die Namen ab und erzeugt für jeden Spieler ein Player-Objekt
void enterNames(std::vector<Player>& players, int playerCount) {
    // Jeder Spieler bekommt ein eigenes Symbol
    const char symbols[] = {'X', 'O', '#', '@'};
    // Alte Spieler entfernen, damit keine doppelt vorkommen
    players.clear();
    for (int i = 0; i < playerCount; i++) {
        std::string name = readName("Name von Spieler " + std::to_string(i + 1) + ": ");
        players.push_back(Player(name, symbols[i]));
    }
}

// Spielablauf: abwechselnd Steine einwerfen, bis das Feld voll ist oder abgebrochen wird
void playGame(std::vector<Player>& players, int playerCount) {
    // Feldgröße ergibt sich aus der Spielerzahl
    Board board(playerCount);
    // Index des Spielers, der gerade dran ist
    int current = 0;

    while (!board.isFull()) {
        // Nach jedem Zug wird das Feld neu ausgegeben
        board.display();
        Player& player = players[current];
        std::cout << player.getName() << " (" << player.getSymbol() << ") ist am Zug.\n";

        // Eingabe ist 1-basiert für den Spieler, intern wird mit 0 begonnen
        int column = readInt("Spalte 1-" + std::to_string(board.getColumns()) + " (0 = Spiel abbrechen): ");
        if (column == 0) {
            std::cout << "Spiel abgebrochen.\n";
            return;
        }
        // Ungültige Spalte: Meldung, derselbe Spieler ist nochmal dran
        if (!board.isColumnValid(column - 1)) {
            std::cout << "Diese Spalte gibt es nicht.\n";
            continue;
        }
        // Volle Spalte: Feld bleibt unverändert, derselbe Spieler ist nochmal dran
        if (!board.placeToken(column - 1, player.getSymbol())) {
            std::cout << "Diese Spalte ist voll. Bitte eine andere waehlen.\n";
            continue;
        }
                // Nach jedem gültigen Zug prüfen, ob der aktuelle Spieler gewonnen hat
        if (board.checkWin(player.getSymbol())) {
            board.display();
            std::cout << player.getName() << " hat gewonnen!\n";
            // Sieg zählen (Grundlage für den späteren Highscore)
            player.addWin();
            return;
        }
        // Zum nächsten Spieler wechseln; Modulo springt nach dem letzten wieder zum ersten
        current = (current + 1) % playerCount;
    }

    // Schleife endet, wenn das Feld voll ist
    board.display();
        std::cout << "Das Spielfeld ist voll.\n";
}

// Hauptprogramm: zeigt das Menü und führt die Auswahl aus
int main() {
    int playerCount = 0;
    std::vector<Player> players;
    bool running = true;

    while (running) {
        showMenu();
        int choice = readInt("Bitte Auswahl eingeben: ");

        switch (choice) {
            case 1:
                // Fehlende Daten werden vor dem Spielstart abgefragt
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
                // Namen werden gelöscht, weil sie zur alten Spielerzahl gehörten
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
                // Speichern, Laden und Highscore folgen in einem späteren Meilenstein
                std::cout << "Diese Funktion kommt in einem spaeteren Meilenstein.\n";
                break;
            case 0:
                // Beendet die Hauptschleife
                running = false;
                break;
            default:
                // Menüwert außerhalb von 0 bis 6
                std::cout << "Bitte eine Zahl von 0 bis 6 eingeben.\n";
        }
    }

    std::cout << "Programm beendet.\n";
    return 0;
}
