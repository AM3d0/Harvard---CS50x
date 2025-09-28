#pragma once
#include "TerminalManager.h"
#include "Tetromino.h"
#include <gtest/gtest.h>

// Jede Zelle besteht aus zwei Werten: 1.) Besetzt oder nicht; 2.) Die Farbe
struct Cell {
  bool occupied = false;

  int color = 12;
};

class Tetris {
public:
  // paramisierter Konstruktor, welcher den TerminalManager initialisiert
  Tetris(TerminalManager *terminalManager);
  // Play Schleife, wo alle wichtige Funktionen integriert sind
  void play();
  // Verarbeitung von Tasten
  bool processUserInput(UserInput userInput);
  // Anzahl an gelöschten Reihen, wenn eine Reihe voll ist
  int deletedRows_;
  // gibt Level wieder
  void getLevel(int level) { level_ = level; }
  // wichitg, um Kommandozeilen zu verarbeiten
  void setRotateKeyLeft(char key) { rotateKeyLeft_ = key; }
  void setRotateKeyRight(char key) { rotateKeyRight_ = key; }

private:
  // Zeiger auf Terminal Objekt
  TerminalManager *terminalManager_;
  // 1D Feld aus Cell Strukuren
  std::vector<Cell> field_;
  // Variable, welches den aktuellen Tetromino speichert
  Tetromino currentTetromino_;
  // Variable, welches den nächsten Tetromino speichert
  Tetromino nextTetromino_;
  char rotateKeyRight_ = 's';
  char rotateKeyLeft_ = 'a';
  int numCols_;
  int numRows_;
  int width_ = 20;
  int height_ = 24;
  int points_ = 0;
  int level_;
  int gameSpeed_;
  // Für Statistik der genutzten Tetrominos
  int iTetromino_ = 0;
  int lTetromino_ = 0;
  int jTetromino_ = 0;
  int tTetromino_ = 0;
  int zTetromino_ = 0;
  int oTetromino_ = 0;
  int sTetromino_ = 0;
  Tetromino generateNextTetromino();
  Tetromino generateRandomTetromino();
  // iterariert einmal über das gesamte Feld und zeichnet alle Zellen mit der
  // passende Farbe, wenn die Zelle besetzt ist
  void drawField();
  void drawBorder();
  int getSpeed() const;
  void drawTexts();
  // dreht Tetromino um 90 Grad nach rechts oder links
  void rotateRight(Tetromino &tetromino);
  void rotateLeft(Tetromino &tetromino);
  // bewegt das Tetromino nach rechts oder links
  void moveLeft(Tetromino &tetromino);
  void moveRight(Tetromino &tetromino);
  // platziert das Tetromino in seiner Anfangsposition
  void placeTetromino(Tetromino &tetromino);
  // Zeichnet den nächsten Tetromino
  void drawNext();
  // Löscht die Zeichnung des nächsten Tetromino, weil der übernächste
  // gezeichnet wird
  void clearNext();
  // markiert eine Zelle entweder als besetzt oder nicht und gibt es eine Farbe
  void setCell(int row, int col, bool occupied, int color);
  //überprüft, ob Zelle besetzt ist, oder nicht
  bool isOccupied(int row, int col) const;
  //überprüft, ob tetromino nach unten fallen kann und lässt ihn dann um 1 Reihe
  // fallen
  void drop(Tetromino &tetromino);
  // Nachdem eine Zeile gelöscht wird, werden alle besetzten Zellen um eins nach
  // unter verschoben
  void shiftRowsDown(int fromRow);
  // lässt Zelle um eins nach unten fallen
  void moveTetromino(Tetromino &tetromino);
  // gibt die Farbe einer bestimmten Zelle wieder
  int getCellColor(int row, int col) const;
  // überprüft, ob nach links oder rechts bewegt werden kann
  bool canMoveLeft(Tetromino &tetromino);
  bool canMoveRight(Tetromino &tetromino);
  //überprüft, ob ein Tetromino nach unten bewegt werden kann
  bool canMoveDown(Tetromino &tetromino);
  // zeichnet punkte und level
  void drawStatistics();
  void countPoints(int count);
  //überprüft, ob eine Position möglich ist
  bool isValidPosition(const std::vector<std::pair<int, int>> &newCoords) const;
  //überprüft, ob eine Reihe voll ist
  void checkFullRow();
  // fixiert ein Tetromino, nachdem es unten angekommen ist
  void fixTetromino();
  // das aktuelle Tetromino bekommt das nächste und das nächste generiert ein
  // neues Tetromino
  void updateGame();
  // überprüft, ob das Ghost Tetromino nach unten bewegt werden kann
  bool canMoveDownGhost(std::vector<std::pair<int, int>> &newCoords);
  // erstellt das ghost Tetromino
  void ghost(Tetromino &tetromino);
  // Tetromino fällt so lange wie möglihc nach unten
  void hardDrop(Tetromino &tetromino);
  // zeichnet die Tetrominos als Statistiken linsk vom Feld
  void drawTetrominoStats();
  void drawStatisticsOfTetrominos(Tetromino &tetromino);
  // löscht Ghost Tetromino
  void clearGhostField();
};
