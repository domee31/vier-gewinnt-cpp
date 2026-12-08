// Verhindert, dass die Datei mehrfach eingebunden wird
#pragma once
// Wird für std::string benötigt (Name des Spielers)
#include <string>

// Die Klasse Player beschreibt einen Spieler mit Name, Symbol und Siegen
class Player {
private:
    // Daten sind private, damit sie nur über die Methoden verändert werden (Kapselung)
    // Name des Spielers
    std::string name;
    // Spielstein-Zeichen, das im Spielfeld angezeigt wird
    char symbol;
    // Anzahl gewonnener Spiele (für den Highscore)
    int wins;

public:
    // Schnittstelle nach außen: Das darf man mit einem Spieler machen
    // Konstruktor: erzeugt einen Spieler mit Namen und Symbol (Siege starten bei 0)
    Player(const std::string& name, char symbol);
    // Gibt den Namen zurück (const: verändert den Spieler nicht)
    const std::string& getName() const;
    // Gibt das Spielsymbol zurück
    char getSymbol() const;
    // Gibt die Anzahl der Siege zurück
    int getWins() const;
    // Erhöht die Siege um 1, wenn der Spieler ein Spiel gewonnen hat
    void addWin();
};
