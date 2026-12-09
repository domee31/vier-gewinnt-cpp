# Vier gewinnt (C++)

Konsolenprogramm "Vier gewinnt", entstanden im Fach Programmiertechnik (Projektaufgabe 2026/2027). Das Programm ist objektorientiert aufgebaut. Aktuell sind zwei Spieler möglich, die Erweiterung auf bis zu vier Spieler folgt.

## Projektziel

- Spielbares Konsolenspiel mit Hauptmenü
- Spielfeld, Spielerwechsel, Gewinn- und Unentschieden-Erkennung
- Später: 3 bis 4 Spieler mit größerem Feld, Speichern/Laden, Highscore

## Kompilieren und Starten

Entwickelt mit Visual Studio 2022 (Windows).

1. Repository herunterladen (auf GitHub: **Code → Download ZIP**) oder mit `git clone` klonen.
2. In Visual Studio 2022 ein neues Projekt anlegen: **Konsolen-App (C++)** bzw. **Leeres Projekt**.
3. Die Dateien aus `src/` (.cpp) und `include/` (.h) zum Projekt hinzufügen.
4. Mit **Strg+F5** starten (ohne Debugging) oder mit **F5** (mit Debugging).

Alternativ mit g++ im Hauptordner:

```
g++ -std=c++17 -Wall -Wextra -Iinclude src/*.cpp -o viergewinnt
./viergewinnt
```

## Bedienung

Nach dem Start erscheint das Hauptmenü:

```
========================================
 VIER GEWINNT - HAUPTMENUE
========================================
1 Neues Spiel starten
2 Anzahl der Spieler festlegen
3 Spielernamen eingeben
4 Spiel speichern
5 Spiel laden
6 Highscore anzeigen
0 Programm beenden
----------------------------------------
```

- Mit **1** startet ein neues Spiel. Fehlen Spieleranzahl oder Namen, werden sie zuerst abgefragt.
- Im Spiel gibst du die Spaltennummer ein. Mit **0** wird das Spiel abgebrochen.
- Ungültige Eingaben, nicht vorhandene und volle Spalten werden abgelehnt, du darfst erneut wählen.

## Klassenübersicht

| Klasse / Datei | Aufgabe |
|----------------|---------|
| `Player` | Speichert Name, Symbol und Siege eines Spielers |
| `Board` | Verwaltet das Spielfeld: Größe, Steine einwerfen, Anzeige, Gewinnprüfung, volles Feld |
| `main.cpp` | Menü, Eingabeprüfung und Spielablauf |

## Spielfeldgröße

Die Größe wird zentral im Konstruktor von `Board` aus der Spielerzahl berechnet:

| Spieler | Spalten | Reihen |
|---------|---------|--------|
| 2 | 7 | 6 |
| 3 | 9 | 8 |
| 4 | 11 | 10 |

## Ordnerstruktur

- `src/` Quelldateien (.cpp)
- `include/` Header (.h)
- `data/` Beispiel-Spielstände und Highscore-Datei
- `docs/` Handout und KI-Prompt-Sammlung
- `tests/` Testfälle

## Aktueller Stand und bekannte Einschränkungen

- Es sind aktuell nur 2 Spieler möglich.
- Speichern, Laden und Highscore sind noch nicht umgesetzt (Menüpunkte 4 bis 6).
