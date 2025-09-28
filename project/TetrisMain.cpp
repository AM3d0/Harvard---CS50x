#include "./TerminalManager.h"
#include "./Tetris.h"
#include "./Tetromino.h"
#include <iostream>
#include <unistd.h>
#include <vector>

int main(int argc, char *argv[]) {
  // initialisiert TerminalManager mit vielen Farben
  TerminalManager terminalManager(
      {{Color(1.0, 1.0, 1.0), Color(0.0, 0.0, 0.0)},         // weiß
       {Color(1.0, 0.0, 0.0), Color(0.0, 0.0, 0.0)},         // Rot
       {Color(0.0, 1.0, 0.0), Color(0.0, 0.0, 0.0)},         // Grün
       {Color(0.0, 0.0, 1.0), Color(0.0, 0.0, 0.0)},         // Blau
       {Color(1.0, 1.0, 0.0), Color(0.0, 0.0, 0.0)},         // Gelb
       {Color(0.0, 1.0, 1.0), Color(0.0, 0.0, 0.0)},         // Türkis
       {Color(1.0, 0.5, 0.0), Color(0.0, 0.0, 0.0)},         // Orange
       {Color(0.5, 0.0, 0.5), Color(0.0, 0.0, 0.0)},         // Lila
       {Color(1.0, 0.0, 0.8), Color(0.0, 0.0, 0.0)},         // Pink
       {Color(0.75, 0.75, 0.75), Color(0.0, 0.0, 0.0)},      // Hellgrau
       {Color(0.58, 0.0, 0.83), Color(0.0, 0.0, 0.0)},       // Dunkles Violett
       {Color(0.44, 0.5, 0.56), Color(0.0, 0.0, 0.0)},       // Stahlblau
       {Color(0.0, 0.0, 0.0), Color(0.0, 0.0, 0.0)},         // Schwarz
       {Color(0.5, 0.5, 0.5), Color(0.0, 0.0, 0.0)},         // Grau
       {Color(0.678, 0.847, 0.902), Color(0.0, 0.0, 0.0)}}); // Hellblau
  // initialisiert Konstruktor mit allen tetris funktionen
  Tetris tetris(&terminalManager);
  // iteriert durch die Kommandozeile, um level, und tasten für drehung
  // anzupassen
  for (int i = 1; i < argc; ++i) {
    std::string arg = argv[i];
    if (arg == "-level" && i + 1 < argc) {
      int level = std::stoi(argv[++i]);
      tetris.getLevel(level);
      tetris.deletedRows_ = level * 10;
    } else if (arg == "-rotateLeft" && i + 1 < argc) {
      tetris.setRotateKeyLeft(argv[++i][0]);
    } else if (arg == "-rotateRight" && i + 1 < argc) {
      tetris.setRotateKeyRight(argv[++i][0]);
    }
  }
  // Funktion um Spiel zu starten und zu spielen
  tetris.play();
}
