#pragma once
#include "TerminalManager.h"
#include <utility>
#include <vector>

// Klasse, welches die 7 Typen beinhaltet
enum class TetrominoType { I, L, J, Z, S, O, T };

class Tetromino {
public:
  // default Konstruktor
  Tetromino();
  // paramisierter Konstrukor. welches die Koordinaten und Farben abhängig vom
  // Typ initialsiert
  Tetromino(TetrominoType type);
  // initialisiert die Koordinaten und Farebn eines Tetorminos
  void initializeCoordinatesAndColor();
  // getter für die private Variable coordinates
  const std::vector<std::pair<int, int>> &getCoordinates() {
    return coordinates_;
  }
  // bewegt ein Tetromino in beliebiger richtung
  void move(int x, int y);
  // getter für typ
  TetrominoType getType() const { return type_; }
  // getter für farbe
  int getColor() const { return color_; }
  // setzt neue koordinaten
  void setCoordinates(const std::vector<std::pair<int, int>> &newCoordinates);

private:
  TetrominoType type_;
  int color_;
  std::vector<std::pair<int, int>> coordinates_;
};
