// Bindet die Klassendeklaration ein, damit die Methoden implementiert werden können
#include "Player.h"

// Konstruktor: setzt Name und Symbol und startet mit 0 Siegen
// (Initialisierungsliste nach dem Doppelpunkt setzt die Werte direkt beim Erzeugen)
Player::Player(const std::string& name, char symbol)
    : name(name), symbol(symbol), wins(0) {
}

// Gibt den Namen zurück (als Referenz, damit keine Kopie entsteht)
const std::string& Player::getName() const {
    return name;
}

// Gibt das Spielsymbol zurück
char Player::getSymbol() const {
    return symbol;
}

// Gibt die Anzahl der Siege zurück
int Player::getWins() const {
    return wins;
}

// Erhöht den Siegzähler um 1 (wird nach einem gewonnenen Spiel aufgerufen)
void Player::addWin() {
    wins++;
}
