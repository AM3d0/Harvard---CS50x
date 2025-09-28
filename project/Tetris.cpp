#include "Tetris.h"
#include <unistd.h>

// paramasierter Konstrukor, der einen Zeiger auf ein terminalManager Objekt als
// Parameter nimmt; initialisert zudem ein 1D Feld
Tetris::Tetris(TerminalManager *terminalManager)
    : terminalManager_{terminalManager}, field_(28 * 23) {
  if (terminalManager_ != nullptr) {
    numRows_ = terminalManager_->numRows();
    numCols_ = terminalManager_->numCols();
  }
  // Das ist wichtig, damit bei jeder Runde eine neue Reiehnfolge an zufälligen
  // Tetrominos entsteht. Dafür wird srand immer abhängig von der aktuellen Zeit
  // erstellt
  srand(static_cast<unsigned int>(time(nullptr)));
  // Falls das Fenster zu klein für das Spiel ist
  if (numRows_ < 25 || numCols_ < 30) {
    throw std::runtime_error(
        "Terminal size too small. Please resize the terminal window.");
  }
  // Zu Beginn wird ein zufälliges Tetromino generiert und auf dem Feld
  // gezeichnet. Das nächste Tetromino wird auch erstellt
  currentTetromino_ = generateRandomTetromino();
  nextTetromino_ = generateNextTetromino();
  placeTetromino(currentTetromino_);
}

// generiert ein zufälliges Tetromino, in dem mod 7 gerechnet wird (für die 7
// versch. Tetrominos)
Tetromino Tetris::generateRandomTetromino() {
  TetrominoType type = static_cast<TetrominoType>(rand() % 7);

  return Tetromino(type);
}

// Speziell für das nächste Tetromino: Wenn das nächste Tetromino dasselbe ist,
// wie das aktuelle, dann wird einmal neu berechnet, wenn immernoch das gleiche,
// dann wird es dabei belassen
Tetromino Tetris::generateNextTetromino() {
  TetrominoType type = static_cast<TetrominoType>(rand() % 7);
  TetrominoType currentType = currentTetromino_.getType();
  if (type == currentType) {
    type = static_cast<TetrominoType>(rand() % 7);
  }
  return Tetromino(type);
}
// wenn ein Tetromino an die untersten Stelle angekommen ist, dann wird es
// fixiert und das
//  nächste Tetromino wird das aktuelle und das übernächste wird generiert
void Tetris::updateGame() {
  fixTetromino();
  currentTetromino_ = nextTetromino_;
  nextTetromino_ = generateNextTetromino();
}
// wenn ein Tetromino an die untersten Stelle angekommen ist, dann wird es
// fixiert
void Tetris::fixTetromino() {
  for (const auto &[row, col] : currentTetromino_.getCoordinates()) {
    setCell(row, col, true, currentTetromino_.getColor());
  }
  drawField();
}
// nimmt das aktuelle Tetromino Objekt, identifiziert den Typen und
// inkrementiert es um 1
void Tetris::drawStatisticsOfTetrominos(Tetromino &tetromino) {
  std::string str;
  switch (tetromino.getType()) {
  case TetrominoType::I:
    iTetromino_ += 1;
    str = std::to_string(iTetromino_);
    terminalManager_->drawString(5, 7, 0, str.c_str());
    break;
  case TetrominoType::J:
    jTetromino_ += 1;
    str = std::to_string(jTetromino_);
    terminalManager_->drawString(7, 7, 0, str.c_str());
    break;
  case TetrominoType::L:
    lTetromino_ += 1;
    str = std::to_string(lTetromino_);
    terminalManager_->drawString(10, 7, 0, str.c_str());
    break;
  case TetrominoType::Z:
    zTetromino_ += 1;
    str = std::to_string(zTetromino_);
    terminalManager_->drawString(13, 7, 0, str.c_str());
    break;
  case TetrominoType::S:
    sTetromino_ += 1;
    str = std::to_string(sTetromino_);
    terminalManager_->drawString(16, 7, 0, str.c_str());
    break;
  case TetrominoType::T:
    tTetromino_ += 1;
    str = std::to_string(tTetromino_);
    terminalManager_->drawString(19, 7, 0, str.c_str());
    break;
  case TetrominoType::O:
    oTetromino_ += 1;
    str = std::to_string(oTetromino_);
    terminalManager_->drawString(22, 7, 0, str.c_str());
    break;
  }
}

// 1. Die alten Koordinaten werden als unbesetzt markiert ( vor allem bei
// Tetrominos wichtig, die zwei Blöcke besitzen, die untereinander sind),
// dadurch wird verhindert, dass der obere Block vom gleichen Tetromino "denkt",
// dass das untere Block von einem unteren Tetromino ist
// 2. Es wird so lange nach unten bewegt, bis es nicht mehr möglich ist
// 3. Tetromino wird mit neuen Koordinaten als besetzt markiert
void Tetris::hardDrop(Tetromino &tetromino) {
  for (const auto &[row, col] : tetromino.getCoordinates()) {
    setCell(row, col, false, tetromino.getColor());
  }
  while (true) {
    if (!canMoveDown(tetromino)) {
      break;
    } else {
      for (const auto &[row, col] : tetromino.getCoordinates()) {
        setCell(row, col, false, tetromino.getColor());
      }
      tetromino.move(1, 0);
    }
  }
  for (const auto &[row, col] : tetromino.getCoordinates()) {
    setCell(row, col, true, tetromino.getColor());
  }
  drawField();
}
// gibt level und punkte wieder
void Tetris::drawStatistics() {
  std::string levelStr = std::to_string(level_);
  terminalManager_->drawString(0, 17, 0, levelStr.c_str());
  std::string pointsStr = std::to_string(points_);
  terminalManager_->drawString(3, 28, 0, pointsStr.c_str());
}
// links vom spielfeld werden alle Tetrominos für die Statistik gezeichnet
void Tetris::drawTetrominoStats() {
  TetrominoType iTetromino = TetrominoType::I;
  Tetromino itetrominoObj(iTetromino);

  TetrominoType tTetromino = TetrominoType::T;
  Tetromino ttetrominoObj(tTetromino);

  TetrominoType lTetromino = TetrominoType::L;
  Tetromino ltetrominoObj(lTetromino);

  TetrominoType jTetromino = TetrominoType::J;
  Tetromino jtetrominoObj(jTetromino);

  TetrominoType oTetromino = TetrominoType::O;
  Tetromino otetrominoObj(oTetromino);

  TetrominoType zTetromino = TetrominoType::Z;
  Tetromino ztetrominoObj(zTetromino);

  TetrominoType sTetromino = TetrominoType::S;
  Tetromino stetrominoObj(sTetromino);

  for (const auto &[x, y] : itetrominoObj.getCoordinates()) {
    terminalManager_->drawPixel(x + 2, y - 13, itetrominoObj.getColor());
  }

  for (const auto &[x, y] : jtetrominoObj.getCoordinates()) {
    terminalManager_->drawPixel(x + 4, y - 13, jtetrominoObj.getColor());
  }
  for (const auto &[x, y] : ltetrominoObj.getCoordinates()) {
    terminalManager_->drawPixel(x + 7, y - 13, ltetrominoObj.getColor());
  }

  for (const auto &[x, y] : ztetrominoObj.getCoordinates()) {
    terminalManager_->drawPixel(x + 10, y - 13, ztetrominoObj.getColor());
  }

  for (const auto &[x, y] : stetrominoObj.getCoordinates()) {
    terminalManager_->drawPixel(x + 13, y - 13, stetrominoObj.getColor());
  }

  for (const auto &[x, y] : ttetrominoObj.getCoordinates()) {
    terminalManager_->drawPixel(x + 16, y - 13, ttetrominoObj.getColor());
  }

  for (const auto &[x, y] : otetrominoObj.getCoordinates()) {
    terminalManager_->drawPixel(x + 19, y - 14, otetrominoObj.getColor());
  }
}

void Tetris::drawTexts() {
  terminalManager_->drawString(0, 2, 0, "Statistics");
  terminalManager_->drawString(0, 14, 0, "Level: ");
  terminalManager_->drawString(3, 23, 0, "Points: ");
  terminalManager_->drawString(5, 23, 0, "Next: ");
}
// das nächste Tetromino wird rechts gezeichnet
void Tetris::drawNext() {
  for (const auto &[x, y] : nextTetromino_.getCoordinates()) {
    terminalManager_->drawPixel(x + 2, y + 13, nextTetromino_.getColor());
  }
}
// Damit das übernächste Tetromino dann gezeichnet wird, muss das aktuelle
// gelöscht werden
void Tetris::clearNext() {
  for (const auto &[x, y] : nextTetromino_.getCoordinates()) {
    terminalManager_->drawPixel(x + 2, y + 13, 12);
  }
}
// zeichnet Rand vom spielfeld und von der statisitik
void Tetris::drawBorder() {
  for (int i = 3; i <= height_; ++i) {
    terminalManager_->drawPixel(i, 10, 0);
    terminalManager_->drawPixel(i, width_ + 1, 0);
  }
  for (int j = 10; j <= width_ + 1; ++j) {
    terminalManager_->drawPixel(height_, j, 0);
  }
  for (int i = 3; i <= height_; ++i) {
    terminalManager_->drawPixel(i, 0, 14);
    terminalManager_->drawPixel(i, 8, 14);
  }

  for (int j = 0; j <= 8; ++j) {
    terminalManager_->drawPixel(height_, j, 14);
  }
  for (int j = 0; j <= 8; ++j) {
    terminalManager_->drawPixel(3, j, 14);
  }
  terminalManager_->refresh();
}

// gibt farbe der zelle wieder
// das ist wichtig, damit im spielfeld alle farben der tetrominos zeichnen kann
int Tetris::getCellColor(int row, int col) const {
  return field_[row * (width_ + 1) + col].color;
}
// iteriert einmal über das gesamte Spielfeld und zeichnet die Zellen mit ihrer
// farbe die besetzt sind
void Tetris::drawField() {
  for (int row = 1; row < height_; ++row) {
    for (int col = 11; col <= width_; ++col) {
      if (isOccupied(row, col)) {
        terminalManager_->drawPixel(row, col, getCellColor(row, col));
      }
      if (!isOccupied(row, col)) {
        terminalManager_->drawPixel(row, col, 12);
      }
    }
  }
  terminalManager_->refresh();
}

// platziert tetromino in der ausgangposition
void Tetris::placeTetromino(Tetromino &tetromino) {
  for (const auto &[x, y] : tetromino.getCoordinates()) {
    setCell(x, y, true, tetromino.getColor());
  }
  drawField();
}
// bewegt tetromino um 1 nach unten
// Warum am Anfang aktuelle Koordinaten löschen ? S.o
void Tetris::moveTetromino(Tetromino &tetromino) {
  for (const auto &[row, col] : tetromino.getCoordinates()) {
    setCell(row, col, false, tetromino.getColor());
  }
  tetromino.move(1, 0);
  for (const auto &[row, col] : tetromino.getCoordinates()) {
    setCell(row, col, true, tetromino.getColor());
  }
  drawField();
}
// bewegt das Tetromino nach links, falls möglich. Dafür werden die alten
// Koordinaten gelöscht, eins nach links und die neuen wieder gemalt
void Tetris::moveLeft(Tetromino &tetromino) {
  if (canMoveLeft(tetromino)) {
    for (const auto &[row, col] : tetromino.getCoordinates()) {
      setCell(row, col, false, 12);
    }

    tetromino.move(0, -1);

    for (const auto &[row, col] : tetromino.getCoordinates()) {
      setCell(row, col, true, tetromino.getColor());
    }
    drawField();
  }
}
// bewegt das Tetromino nach rechts, falls möglich. Dafür werden die alten
// Koordinaten gelöscht, eins nach rechts und die neuen wieder gemalt
void Tetris::moveRight(Tetromino &tetromino) {
  if (canMoveRight(tetromino)) {
    for (const auto &[row, col] : tetromino.getCoordinates()) {
      setCell(row, col, false, 12);
    }
    tetromino.move(0, 1);

    for (const auto &[row, col] : tetromino.getCoordinates()) {
      setCell(row, col, true, tetromino.getColor());
    }
    drawField();
  }
}

//überprüft, ob unter das Tetromino frei ist und bewegt dieses eins nach unten
void Tetris::drop(Tetromino &tetromino) {
  if (canMoveDown(tetromino)) {
    moveTetromino(tetromino);
    drawField();
  }
}

//überprüft, ob eine Bewegung anch links möglich ist. Dafür werden zuerst die
// alten Koordinaten gelöscht. Warum ? s.o. Falls eine bewegung nach links
// möglich ist, d.h kein Tetromino und kein rand dann wird true zurückgegebn
bool Tetris::canMoveLeft(Tetromino &tetromino) {

  for (const auto &[row, col] : tetromino.getCoordinates()) {
    setCell(row, col, false, 12);
  }
  for (const auto &[row, col] : tetromino.getCoordinates()) {
    int newCol = col - 1;
    if (newCol < 11 || (isOccupied(row, newCol))) {

      return false;
    }
  }
  for (const auto &[row, col] : tetromino.getCoordinates()) {
    setCell(row, col, true, tetromino.getColor());
  }
  return true;
}
//überprüft, ob eine Bewegung anch rechts möglich ist. Dafür werden zuerst die
// alten Koordinaten gelöscht. Warum ? s.o. Falls eine bewegung nach rechts
// möglich ist, d.h kein Tetromino und kein rand dann wird true zurückgegebn
bool Tetris::canMoveRight(Tetromino &tetromino) {

  for (const auto &[row, col] : tetromino.getCoordinates()) {
    setCell(row, col, false, 12);
  }
  for (const auto &[row, col] : tetromino.getCoordinates()) {
    int newCol = col + 1;
    if (newCol > width_ || (isOccupied(row, newCol))) {

      return false;
    }
  }
  for (const auto &[row, col] : tetromino.getCoordinates()) {
    setCell(row, col, true, tetromino.getColor());
  }
  return true;
}
//überprüft, ob eine Bewegung anch unten möglich ist. Dafür werden zuerst die
// alten Koordinaten gelöscht. Warum ? s.o. Falls eine bewegung nach unten
// möglich ist, d.h kein Tetromino und kein rand dann wird true zurückgegebn
// Gleichzeitig wird sichergestellt, dass das GeistTetromino ignoreiert wird,
// indem die Farbe überprüft wird
bool Tetris::canMoveDown(Tetromino &tetromino) {

  for (const auto &[row, col] : tetromino.getCoordinates()) {
    setCell(row, col, false, 12);
  }
  for (const auto &[row, col] : tetromino.getCoordinates()) {
    int newRow = row + 1;
    if (newRow >= height_ ||
        (isOccupied(newRow, col) && getCellColor(newRow, col) != 13)) {

      return false;
    }
  }
  for (const auto &[row, col] : tetromino.getCoordinates()) {
    setCell(row, col, true, tetromino.getColor());
  }
  return true;
}

// wie canMoveDown
bool Tetris::canMoveDownGhost(std::vector<std::pair<int, int>> &newCoords) {
  for (const auto &[row, col] : newCoords) {
    setCell(row, col, false, 12);
  }
  for (const auto &[row, col] : newCoords) {
    int newRow = row + 1;
    if (newRow >= height_ || isOccupied(newRow, col)) {
      return false;
    }
  }
  return true;
}
// abhängig von der anzahl der aufeinmal gelöschten Zellen
void Tetris::countPoints(int count) {
  switch (count) {
  case 1:
    points_ += 40 * (level_ + 1);
    break;
  case 2:
    points_ += 100 * (level_ + 1);
    break;
  case 3:
    points_ += 300 * (level_ + 1);
    break;
  case 4:
    points_ += 1200 * (level_ + 1);
  }
}
// abhängig vom Level wird die geschwindigkeit( die nachher richtig verrechnet
// wird) zurückgegeben
int Tetris::getSpeed() const {
  if (level_ == 0)
    return 48;
  else if (level_ == 1)
    return 43;
  else if (level_ == 2)
    return 38;
  else if (level_ == 3)
    return 33;
  else if (level_ == 4)
    return 28;
  else if (level_ == 5)
    return 23;
  else if (level_ == 6)
    return 18;
  else if (level_ == 7)
    return 13;
  else if (level_ == 8)
    return 8;
  else if (level_ == 9)
    return 6;
  else if (level_ >= 10 && level_ <= 12)
    return 5;
  else if (level_ >= 13 && level_ <= 15)
    return 4;
  else if (level_ >= 16 && level_ <= 18)
    return 3;
  else if (level_ >= 19 && level_ <= 28)
    return 2;
  else if (level_ >= 29)
    return 1;
  else
    return 48;
}
//überprüft, ob es voll Reihen gibt
void Tetris::checkFullRow() {
  int count = 0;
  int countDeletedRows = 0;
  // iterariert über das gesamte Feld
  for (int row = 1; row < height_; ++row) {
    for (int col = 11; col <= width_; ++col) {
      // falls eine Zelle besetzt ist wird hochgezählt
      if (isOccupied(row, col)) {
        count += 1;
      }
      // sind 10 Zellen pro Reihe besetzt, so wird die gesamte Reihe gelöscht
      if (count == 10) {
        deletedRows_ += 1;
        countDeletedRows += 1;
        for (int i = 11; i <= width_; i++) {
          setCell(row, i, false, 12);
        } // alle besetzten Zellen dadrüber werden um eins nach unten verschoben
        shiftRowsDown(row);
        drawField();
      }
    }
    // count wird zurückgesetzt und die nächste Reihe wird überprüft
    count = 0;
  }
  countPoints(countDeletedRows);
  countDeletedRows = 0;
  level_ = deletedRows_ / 10;
  drawField();
}
// iterariert ab die reihe, die gerade gelöscht wurde
void Tetris::shiftRowsDown(int fromRow) {
  for (int row = fromRow; row >= 0; --row) {
    for (int col = 11; col <= width_; ++col) {
      // beobachtet nur die besetzten Zellen( weil nur die nach unten verschoben
      // werden)
      if (isOccupied(row, col)) {
        // wenn dadrunter kein besetzts Feld, dann wird nach unten verschoben
        // und die alten koord. zurückgesetzt
        if (!isOccupied(row + 1, col)) {
          setCell(row + 1, col, true, getCellColor(row, col));
          setCell(row, col, false, 12);
        }
      }
    }
  }
}

void Tetris::play() {
  // zeichnet Rand, Statistiken und nächstes Tetromino
  drawBorder();
  drawTexts();
  drawNext();
  drawTetrominoStats();
  // solange nicht esc
  while (processUserInput(terminalManager_->getUserInput())) {
    // wenn es oben noch platz gibt (man hat noch nicht verloren)
    if (canMoveDown(currentTetromino_)) {
      // Statistiken werden aktualisiert
      drawStatistics();
      // Geschwindigkeit wird berechnet: level 0: 48 * 1000000/60; während
      // dessen werden tasten noch registriert (alle 1000000/60 ms)
      for (int i = 0; i < getSpeed(); i++) {
        usleep(1000000 / 60);
        if (!processUserInput(terminalManager_->getUserInput())) {
          return;
        }
      }
      // Ghost tetromino wird gezeichnet
      ghost(currentTetromino_);
      // 1 mal nach unten falls möglich ( und das jede iteration, spricht die
      // ganze zeit nach unten)
      drop(currentTetromino_);
      // falls tetromino nach unten angekommen ist:
      if (!canMoveDown(currentTetromino_)) {
        // gespawnter tetromino wird in die statisitik registriert
        drawStatisticsOfTetrominos(currentTetromino_);
        // feld für nächstes tetromino wird gelöscht
        clearNext();
        // es wird geupdated
        updateGame();
        // es wird überprüft, ob es volle reihen gibt
        checkFullRow();
        // es wird das (über)nächste tetromino gezeichnet
        drawNext();
        // es wird das nächste Tetromino in seiner Anfangsposition gezeichnet
        placeTetromino(currentTetromino_);
      }
    }
    // falls eine bewegung nahc unten zu Beginn direkt nicht mehr möglich ist,
    // wird die schleife unterbrochen
    else {
      break;
    }
  }
}
// nach link rotiert
void Tetris::rotateLeft(Tetromino &tetromino) {
  std::vector<std::pair<int, int>> newCoordinates;
  std::vector<std::pair<int, int>> newC;
  int dx, dy;
  // spezialfall für das I Tetromino
  if (tetromino.getType() == TetrominoType::I) {
    // die dritte Koordinate wird als Rotationspunkt genommen
    dx = tetromino.getCoordinates()[2].first;
    dy = tetromino.getCoordinates()[2].second;
    // wenn das Tetromino waagerecht ist
    if (tetromino.getCoordinates()[0].first == dx) {
      // wirds senkrecht
      newC = {{dx - 2, dy}, {dx - 1, dy}, {dx, dy}, {dx + 1, dy}};
    } // sonst umgekehrt
    else {
      newC = {{dx, dy - 2}, {dx, dy - 1}, {dx, dy}, {dx, dy + 1}};
    }
    //überprüft, ob pos möglich ist
    if (isValidPosition(newC)) {
      // altes Tetromino löschen
      for (const auto &[x, y] : tetromino.getCoordinates()) {
        setCell(x, y, false, 12);
      }
      // neue Koordinaten gesetzt
      tetromino.setCoordinates(newC);
      // neues Tetromino gezeichnet
      for (const auto &[x, y] : tetromino.getCoordinates()) {
        setCell(x, y, true, tetromino.getColor());
      }
      drawField();
    } // Frühzeitige Rückkehr, da wir bereits rotiert haben
  }

  if (tetromino.getType() == TetrominoType::O) {
    return; // O-Tetromino rotiert nicht
  }
  // Für alle anderen, wird die zweite Koordinate als Rotationspunkt genommen
  dx = tetromino.getCoordinates()[1].first;
  dy = tetromino.getCoordinates()[1].second;

  // alte Position löschen
  for (const auto &[x, y] : tetromino.getCoordinates()) {
    setCell(x, y, false, 12);
  }

  // neue Koordinaten berechnen, in dem eine neue 90 Grad drehung errechnet wird
  for (const auto &[row, col] : tetromino.getCoordinates()) {
    int newRow = -col + dy + dx;
    int newCol = row - dx + dy;
    //überprüft falls Kollision
    if (newCol >= width_ || isOccupied(newRow, newCol) || newCol < 11) {
      return;
    }
    // speichert die koordinaten unter newCoordinates
    newCoordinates.push_back({newRow, newCol});
  }
  // falls möglich, neue koordinaten setzten und zeichnen
  if (isValidPosition(newCoordinates)) {
    tetromino.setCoordinates(newCoordinates);
    for (const auto &[x, y] : newCoordinates) {
      setCell(x, y, true, tetromino.getColor());
    }
    drawField();
  }
}
// dasselbe wie nach links rotieren
void Tetris::rotateRight(Tetromino &tetromino) {
  std::vector<std::pair<int, int>> newCoordinates;
  std::vector<std::pair<int, int>> newC;
  int dx, dy;

  if (tetromino.getType() == TetrominoType::I) {
    dx = tetromino.getCoordinates()[2].first;
    dy = tetromino.getCoordinates()[2].second;

    if (tetromino.getCoordinates()[0].first == dx) {
      newC = {{dx - 2, dy}, {dx - 1, dy}, {dx, dy}, {dx + 1, dy}};
    } else {
      newC = {{dx, dy - 2}, {dx, dy - 1}, {dx, dy}, {dx, dy + 1}};
    }

    if (isValidPosition(newC)) {
      for (const auto &[x, y] : tetromino.getCoordinates()) {
        setCell(x, y, false, 12);
      }
      tetromino.setCoordinates(newC);
      for (const auto &[x, y] : tetromino.getCoordinates()) {
        setCell(x, y, true, tetromino.getColor());
      }
      drawField();
    }
  }

  if (tetromino.getType() == TetrominoType::O) {
    return;
  } else {
    dx = tetromino.getCoordinates()[1].first;
    dy = tetromino.getCoordinates()[1].second;

    for (const auto &[x, y] : tetromino.getCoordinates()) {
      setCell(x, y, false, 12);
    }

    for (const auto &[row, col] : tetromino.getCoordinates()) {
      int newRow = col - dy + dx;
      int newCol = -row + dx + dy;
      if (newCol >= width_ || isOccupied(newRow, newCol) || newCol < 11) {
        return;
      }
      newCoordinates.push_back({newRow, newCol});
    }

    if (isValidPosition(newCoordinates)) {
      tetromino.setCoordinates(newCoordinates);
      for (const auto &[x, y] : newCoordinates) {
        setCell(x, y, true, tetromino.getColor());
      }
      drawField();
    }
  }
}
// GeistTetromino wird gezeichnet
void Tetris::ghost(Tetromino &tetromino) {
  // Der alte wird gelöscht
  clearGhostField();
  std::vector<std::pair<int, int>> ghostCoordinates =
      tetromino.getCoordinates();
  // solange eine bewegung nach unten möglich ist, wird 1 Reihe nach unten
  // bewegt
  while (true) {
    std::vector<std::pair<int, int>> nextCoordinates = ghostCoordinates;
    if (!canMoveDownGhost(nextCoordinates)) {
      break;
    }
    for (auto &[row, col] : nextCoordinates) {
      row += 1;
    }

    ghostCoordinates = nextCoordinates;
  }
  // Falls Zelle nicht besetzt, wird das Geist Tetromino gezeichnet
  for (const auto &[row, col] : ghostCoordinates) {
    if (!isOccupied(row, col)) {
      setCell(row, col, true, 13);
    }
  }
  drawField();
}

// Zelle wird besetzt oder nicht und w erhält farbe
// berechnung für 1 D Feld
void Tetris::setCell(int row, int col, bool occupied, int color) {
  field_[row * (width_ + 1) + col].occupied = occupied;
  field_[row * (width_ + 1) + col].color = color;
}

//überprüft ob besetzt
bool Tetris::isOccupied(int row, int col) const {
  return field_[row * (width_ + 1) + col].occupied;
}
// alles was die farbe grau hat (ghostfarbe), wird auf unbesetzt gemacht und die
// zelle wird schwarz bemalt
void Tetris::clearGhostField() {
  int greyColor = 13;
  for (int row = 1; row < height_; ++row) {
    for (int col = 11; col <= width_; ++col) {
      int index = row * (width_ + 1) + col;
      if (field_[index].color == greyColor) {
        field_[index].occupied = false;
        field_[index].color = 12;
      }
    }
  }
}
// überprüft ob koordinaten gültig sind ( linker und rechter rand und ob zelle
// besetzt)
bool Tetris::isValidPosition(
    const std::vector<std::pair<int, int>> &newCoords) const {
  for (const auto &[x, y] : newCoords) {
    if (y < 11 || y >= width_ || isOccupied(x, y)) {
      return false;
    }
  }
  return true;
}

// verarbeitet tasteneigaben
bool Tetris::processUserInput(UserInput userInput) {
  if (userInput.keycode_ == rotateKeyLeft_) {
    if (canMoveDown(currentTetromino_)) {
      rotateLeft(currentTetromino_);
    }
    return true;
  } else if (userInput.keycode_ == rotateKeyRight_) {
    if (canMoveDown(currentTetromino_)) {
      rotateRight(currentTetromino_);
    }
    return true;
  }
  switch (userInput.keycode_) {
  case 27:
    return false;
    break;
  case 258:
    if (canMoveDown(currentTetromino_)) {
      moveTetromino(currentTetromino_);
      points_ += 1;
    }
    return true;
    break;
  case 32:
    if (canMoveDown(currentTetromino_)) {
      hardDrop(currentTetromino_);
      points_ += 30;
    }
  case 260:
    if (canMoveDown(currentTetromino_)) {
      moveLeft(currentTetromino_);
    }
    return true;
    break;
  case 261:
    if (canMoveDown(currentTetromino_)) {
      moveRight(currentTetromino_);
    }
    return true;
  }
  return true;
}
