#include <cstdlib>
#include <ctime>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

int side;
int mineCount;

void chooseDifficulty() {
  cout << "0. BEGINNER\n1. INTERMEDIATE\n2. ADVANCED\n";
  cout << "ENTER CHOICE (0-2): ";
  int choice;
  cin >> choice;
  switch (choice) {
  case 0:
    side = 9;
    mineCount = 10;
    break;
  case 1:
    side = 16;
    mineCount = 40;
    break;
  case 2:
    side = 24;
    mineCount = 99;
    break;
  default:
    exit(0);
  }
}

void init(vector<vector<char>> &board) {
  board.resize(side, vector<char>(side, '-'));
}

void placeMines(vector<vector<char>> &board,
                vector<pair<int, int>> &mineLocations) {
  int placedMines = 0;

  while (placedMines < mineCount) {
    int row = rand() % side;
    int col = rand() % side;

    if (board[row][col] != '*') {
      board[row][col] = '*';                       
      mineLocations.push_back(make_pair(row, col)); 
      placedMines++;
    }
  }
}

void calculateAdjMines(vector<vector<char>> &board,
                       const vector<pair<int, int>> &mineLocations) {
  for (const auto &mine : mineLocations) {
    int row = mine.first;
    int col = mine.second;
    for (int i = -1; i <= 1; i++) {
      for (int j = -1; j <= 1; j++) {
        int newRow = row + i, newCol = col + j;
        if (newRow >= 0 && newRow < board.size() && newCol >= 0 &&
            newCol < board[0].size() && board[newRow][newCol] != '*') {
          if (board[newRow][newCol] == '-') {
            board[newRow][newCol] = '1';
          } else {
            board[newRow][newCol]++;
          }
        }
      }
    }
  }
}

void revealCell(vector<vector<char>> &realBoard, vector<vector<bool>> &revealed,
                vector<vector<char>> &myBoard, int row, int col) {

  if (row < 0 || row >= realBoard.size() || col < 0 ||
      col >= realBoard[0].size() || revealed[row][col] ||
      realBoard[row][col] == '*') {
    return;
  }

  revealed[row][col] = true;

  myBoard[row][col] = realBoard[row][col];

  if (realBoard[row][col] == '0') {
    for (int dx = -1; dx <= 1; dx++) {
      for (int dy = -1; dy <= 1; dy++) {
        int newRow = row + dx;
        int newCol = col + dy;
        revealCell(realBoard, revealed, myBoard, newRow, newCol);
      }
    }
  }
}

void displayBoard(const vector<vector<char>> &board) {
  for (int i = 0; i < side; i++) {
    for (int j = 0; j < side; j++) {
      cout << board[i][j] << " ";
    }
    cout << endl;
  }
}

int main() {
  chooseDifficulty();

  vector<vector<char>> realBoard(side, vector<char>(side, '0'));
  vector<vector<char>> myBoard(side, vector<char>(side, '-'));
  vector<pair<int, int>> mineLocations;
  vector<vector<bool>> revealed(side, vector<bool>(side, false));

  placeMines(realBoard, mineLocations);
  calculateAdjMines(realBoard, mineLocations);

  int movesLeft = side * side - mineCount, x, y;
  bool gameOver = false;

  while (!gameOver && movesLeft > 0) {

    cout << "Minesweeper\n";
    displayBoard(myBoard);

    cout << "\nEnter row and column to reveal (0-based index): ";
    cin >> x >> y;

    if (x < 0 || x >= side || y < 0 || y >= side) {
      cout << "Invalid input. Please try again.\n";
      continue;
    }

    if (realBoard[x][y] == '*') {
      gameOver = true;
      cout << "Game Over! You hit a mine!\n";
      displayBoard(realBoard);
      break;
    } else {
  
      if (!revealed[x][y]) {
        revealCell(realBoard, revealed, myBoard, x, y);
        movesLeft--;
      }
    }

    if (movesLeft == 0) {
      cout << "Congratulations! You've cleared the minefield!\n";
      gameOver = true;
    }
  }

  return 0;
}
