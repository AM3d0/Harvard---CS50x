#include "Tetromino.h"
// Konstruktor, welches ein Tetromino mit typ initialisiert
Tetromino::Tetromino(TetrominoType type) : type_(type) {
  initializeCoordinatesAndColor();
}

Tetromino::Tetromino(){};

// Zugriff auf Koordinaten, die verändert werden können
void Tetromino::move(int x, int y) {
  for (auto &[row, col] : coordinates_) {
    row += x;
    col += y;
  }
}

// nimmt koordinaten als Parameten und aktualisiert die aktuellen koordinaten
void Tetromino::setCoordinates(
    const std::vector<std::pair<int, int>> &newCoordinates) {
  coordinates_ = newCoordinates;
}

// initialisert koordinaten und farbe abhängig vom typ
void Tetromino::initializeCoordinatesAndColor() {
  color_ = 0;
  switch (type_) {
  case TetrominoType::I:
    coordinates_ = {{3, 14}, {3, 15}, {3, 16}, {3, 17}};
    color_ = 1;
    break;
  case TetrominoType::L:
    coordinates_ = {{4, 14}, {3, 15}, {3, 14}, {3, 16}};
    color_ = 2;
    break;
  case TetrominoType::J:
    coordinates_ = {{3, 14}, {3, 15}, {3, 16}, {4, 16}};
    color_ = 3;
    break;
  case TetrominoType::Z:
    coordinates_ = {{3, 14}, {3, 15}, {4, 15}, {4, 16}};
    color_ = 4;
    break;
  case TetrominoType::S:
    coordinates_ = {{4, 14}, {3, 15}, {4, 15}, {3, 16}};
    color_ = 5;
    break;
  case TetrominoType::O:
    coordinates_ = {{3, 15}, {3, 16}, {4, 15}, {4, 16}};
    color_ = 6;
    break;
  case TetrominoType::T:
    coordinates_ = {{3, 14}, {3, 15}, {4, 15}, {3, 16}};
    color_ = 7;
    break;
  }
}
