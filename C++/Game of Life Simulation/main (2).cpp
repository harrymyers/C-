#include <cstdlib>
#include <ctime>
#include <iostream>
#include <vector>

using namespace std;

class Organism {
protected:
  int x, y;
  int timeSurvived;

public:
  Organism(int x, int y) : x(x), y(y), timeSurvived(0) {}

  virtual ~Organism() {}

  virtual void move(vector<vector<Organism *>> &grid) = 0;

  int getX() const { return x; }
  int getY() const { return y; }
};

class Ant : public Organism {
public:
  Ant(int x, int y) : Organism(x, y) {}

  void move(vector<vector<Organism *>> &grid) override {
    timeSurvived++;
    int direction = rand() % 4;
    int newX = x, newY = y;

    // Move in the selected direction
    switch (direction) {
    case 0:
      if (x != 0) {
        newX = x - 1;
      }
      break;
    case 1:
      if (x != 19) {
        newX = x + 1;
      }
      break;
    case 2:
      if (y != 0) {
        newY = y - 1;
      }
      break;
    case 3:
      if (y != 19) {
        newY = y + 1;
      }
      break;
    }

    if (!grid[newX][newY]) {
      grid[newX][newY] = this;
      grid[x][y] = nullptr;
      x = newX;
      y = newY;
    }

    if (timeSurvived % 3 == 0) {
      // Check adjacent cells for breeding
      if (x > 0 && !grid[x - 1][y]) {
        grid[x - 1][y] = new Ant(x - 1, y);
      } else if (x < 19 && !grid[x + 1][y]) {
        grid[x + 1][y] = new Ant(x + 1, y);
      } else if (y > 0 && !grid[x][y - 1]) {
        grid[x][y - 1] = new Ant(x, y - 1);
      } else if (y < 19 && !grid[x][y + 1]) {
        grid[x][y + 1] = new Ant(x, y + 1);
      }
    }
  }
};

class Doodlebug : public Organism {
  int timeSinceLastMeal;

public:
  Doodlebug(int x, int y) : Organism(x, y), timeSinceLastMeal(0) {}

  void move(vector<vector<Organism *>> &grid) override {
    // moves to an adjacent cell and eats ant if it finds one
    // starves in 3 steps without eating an ant
    // after 8 moves it breeds
    timeSurvived++;
    timeSinceLastMeal++;

    if (x > 0 && grid[x - 1][y] && dynamic_cast<Ant *>(grid[x - 1][y])) {
      delete grid[x - 1][y];
      grid[x - 1][y] = this;
      grid[x][y] = nullptr;
      x--;
      timeSinceLastMeal = 0;
    } else if (x < 19 && grid[x + 1][y] &&
               dynamic_cast<Ant *>(grid[x + 1][y])) {
      delete grid[x + 1][y];
      grid[x + 1][y] = this;
      grid[x][y] = nullptr;
      x++;
      timeSinceLastMeal = 0;
    } else if (y > 0 && grid[x][y - 1] && dynamic_cast<Ant *>(grid[x][y - 1])) {
      delete grid[x][y - 1];
      grid[x][y - 1] = this;
      grid[x][y] = nullptr;
      y--;
      timeSinceLastMeal = 0;
    } else if (y < 19 && grid[x][y + 1] &&
               dynamic_cast<Ant *>(grid[x][y + 1])) {
      delete grid[x][y + 1];
      grid[x][y + 1] = this;
      grid[x][y] = nullptr;
      y++;
      timeSinceLastMeal = 0;
    } else {
      int direction = rand() % 4;
      int newX = x, newY = y;

      switch (direction) {
      case 0:
        if (x != 0) {
          newX = x - 1;
        }
        break;
      case 1:
        if (x != 19) {
          newX = x + 1;
        }
        break;
      case 2:
        if (y != 0) {
          newY = y - 1;
        }
        break;
      case 3:
        if (y != 19) {
          newY = y + 1;
        }
        break;
      }

      if (!grid[newX][newY]) {
        grid[newX][newY] = this;
        grid[x][y] = nullptr;
        x = newX;
        y = newY;
      }
    }

    if (timeSurvived % 8 == 0) {
      if (x > 0 && !grid[x - 1][y]) {
        grid[x - 1][y] = new Doodlebug(x - 1, y);
      } else if (x < 19 && !grid[x + 1][y]) {
        grid[x + 1][y] = new Doodlebug(x + 1, y);
      } else if (y > 0 && !grid[x][y - 1]) {
        grid[x][y - 1] = new Doodlebug(x, y - 1);
      } else if (y < 19 && !grid[x][y + 1]) {
        grid[x][y + 1] = new Doodlebug(x, y + 1);
      }
    }

    if (timeSinceLastMeal >= 3) {
      grid[x][y] = nullptr;
      delete this;
    }
  }
};

void initializeWorld(vector<vector<Organism *>> &grid, int antCount,
                     int doodlebugCount) {
  // Initialize the grid with nullptrs
  grid.assign(20, vector<Organism *>(20, nullptr));

  // Randomly place ants
  while (antCount > 0) {
    int x = rand() % 20;
    int y = rand() % 20;
    if (!grid[x][y]) {
      grid[x][y] = new Ant(x, y);
      antCount--;
    }
  }

  // Randomly place doodlebugs
  while (doodlebugCount > 0) {
    int x = rand() % 20;
    int y = rand() % 20;
    if (!grid[x][y]) {
      grid[x][y] = new Doodlebug(x, y);
      doodlebugCount--;
    }
  }
}

void simulateTimeStep(vector<vector<Organism *>> &grid) {
  for (int i = 0; i < 20; i++) {
    for (int j = 0; j < 20; j++) {
      if (dynamic_cast<Doodlebug *>(grid[i][j])) {
        grid[i][j]->move(grid);
      }
    }
  }

  for (int i = 0; i < 20; i++) {
    for (int j = 0; j < 20; j++) {
      if (dynamic_cast<Ant *>(grid[i][j])) {
        grid[i][j]->move(grid);
      }
    }
  }
}

void displayWorld(const vector<vector<Organism *>> &grid) {
  for (const auto &row : grid) {
    for (Organism *org : row) {
      if (!org) {
        cout << "-"; // Empty cell
      } else if (dynamic_cast<Ant *>(org)) {
        cout << "o"; // Ant
      } else if (dynamic_cast<Doodlebug *>(org)) {
        cout << "X"; // Doodlebug
      }
    }
    cout << endl;
  }
}

int main() {
  srand(time(nullptr)); // Seed the random number generator
  int totalSteps;
  cin >> totalSteps;
  vector<vector<Organism *>> world;
  initializeWorld(world, 100, 5);
  displayWorld(world);
  for (int timeStep = 0; timeStep < totalSteps; timeStep++) {
    simulateTimeStep(world);
    cout << endl << endl;
    displayWorld(world);
  }

  for (auto &row : world) {
    for (Organism *org : row) {
      delete org;
    }
  }

  return 0;
}
