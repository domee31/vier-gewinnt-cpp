// Verhindert, dass die Datei mehrfach eingebunden wird
#pragma once
// Wird für std::vector (das Spielfeld) benötigt
#include <vector>

// Die Klasse Board verwaltet das Spielfeld und die Züge
class Board {
private:
    // Spielfeld als Tabelle: grid[Zeile][Spalte], '.' bedeutet leeres Feld
    std::vector<std::vector<char>> grid;
    // Anzahl der Zeilen (hängt von der Spielerzahl ab)
    int rows;
    // Anzahl der Spalten (hängt von der Spielerzahl ab)
    int columns;

public:
    // Konstruktor: erzeugt ein Feld, dessen Größe von der Spielerzahl abhängt
    Board(int playerCount);
    // Gibt die Anzahl der Zeilen zurück
    int getRows() const;
    // Gibt die Anzahl der Spalten zurück
    int getColumns() const;
    // Prüft, ob die Spaltennummer im Spielfeld liegt
    bool isColumnValid(int column) const;
    // Prüft, ob in der Spalte kein Platz mehr frei ist
    bool isColumnFull(int column) const;
    // Wirft einen Stein in die Spalte; gibt false zurück, wenn der Zug nicht möglich ist
    bool placeToken(int column, char symbol);
    // Gibt das Spielfeld in der Konsole aus
    void display() const;
        // Prüft, ob der Spieler mit diesem Symbol vier in einer Reihe hat
    bool checkWin(char symbol) const;
    // Prüft, ob das ganze Feld voll ist (Grundlage für ein Unentschieden)
    bool isFull() const;
};
