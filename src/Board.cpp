// Bindet die Klassendeklaration ein
#include "Board.h"
// Wird für die Ausgabe in der Konsole (std::cout) benötigt
#include <iostream>

// Konstruktor: berechnet die Feldgröße zentral aus der Spielerzahl
Board::Board(int playerCount) {
    // Pro Spieler über 2 kommen 2 Spalten und 2 Reihen dazu
    int extra = (playerCount - 2) * 2;
    // Grundgröße 7 Spalten und 6 Reihen plus Erweiterung
    columns = 7 + extra;
    rows = 6 + extra;
    // Feld mit '.' füllen, also komplett leer
    grid = std::vector<std::vector<char>>(rows, std::vector<char>(columns, '.'));
}

// Gibt die Anzahl der Zeilen zurück
int Board::getRows() const {
    return rows;
}

// Gibt die Anzahl der Spalten zurück
int Board::getColumns() const {
    return columns;
}

// Gültig ist eine Spalte nur zwischen 0 und columns - 1
bool Board::isColumnValid(int column) const {
    return column >= 0 && column < columns;
}

// Es reicht, die oberste Zeile zu prüfen: Ist sie belegt, ist die Spalte voll
bool Board::isColumnFull(int column) const {
    return grid[0][column] != '.';
}

// Wirft einen Stein ein; er fällt bis zum untersten freien Feld
bool Board::placeToken(int column, char symbol) {
    // Ungültige Spalte: Zug wird abgelehnt
    if (!isColumnValid(column)) {
        return false;
    }
    // Volle Spalte: Zug wird abgelehnt, am Feld ändert sich nichts
    if (isColumnFull(column)) {
        return false;
    }
    // Von unten nach oben suchen, das erste freie Feld bekommt den Stein
    for (int row = rows - 1; row >= 0; row--) {
        if (grid[row][column] == '.') {
            grid[row][column] = symbol;
            return true;
        }
    }
    // Sollte nie erreicht werden, da die Spalte vorher als nicht voll geprüft wurde
    return false;
}

// Gibt das Spielfeld aus
void Board::display() const {
    // Kopfzeile mit den Spaltennummern (1 bis columns)
    std::cout << "\n ";
    for (int c = 1; c <= columns; c++) {
        // Bei Zahlen unter 10 ein Leerzeichen mehr, damit die Nummern über den Spalten stehen
        std::cout << c << (c < 10 ? "  " : " ");
    }
    std::cout << "\n";
    // Jede Zeile des Feldes ausgeben
    for (int r = 0; r < rows; r++) {
        std::cout << " ";
        for (int c = 0; c < columns; c++) {
            std::cout << grid[r][c] << "  ";
        }
        std::cout << "\n";
    }
    std::cout << "\n";
}

// Das Feld ist voll, wenn jede einzelne Spalte voll ist
bool Board::isFull() const {
    for (int c = 0; c < columns; c++) {
        if (!isColumnFull(c)) {
            return false;
        }
    }
    return true;
}

// Prüft für jedes Feld, ob von dort aus vier gleiche Symbole in einer Reihe liegen
bool Board::checkWin(char symbol) const {
    // Vier Richtungen als Schritte (Zeile, Spalte):
    // waagerecht, senkrecht, diagonal nach unten rechts, diagonal nach oben rechts
    const int dRow[] = {0, 1, 1, -1};
    const int dCol[] = {1, 0, 1, 1};

    // Jedes Feld des Spielfelds durchgehen
    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < columns; c++) {
            // Felder mit anderem Inhalt interessieren nicht
            if (grid[r][c] != symbol) {
                continue;
            }
            // Von diesem Feld aus in alle vier Richtungen schauen
            for (int d = 0; d < 4; d++) {
                // Das Startfeld zählt schon als erster Stein
                int count = 1;
                while (count < 4) {
                    int nr = r + dRow[d] * count;
                    int nc = c + dCol[d] * count;
                    // Abbruch, wenn das Feld außerhalb liegt oder ein anderes Symbol enthält
                    if (nr < 0 || nr >= rows || nc < 0 || nc >= columns || grid[nr][nc] != symbol) {
                        break;
                    }
                    count++;
                }
                // Vier gleiche Steine in einer Reihe gefunden
                if (count == 4) {
                    return true;
                }
            }
        }
    }
    // Keine Vierer-Reihe gefunden
    return false;
}
