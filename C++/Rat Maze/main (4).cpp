#include <iostream>
#include <vector>
//1000011010011100001011111
//1010011111010101101101101
using namespace std;

bool isValid(vector<vector<int>>& maze, int x, int y, int N) {
    return x >= 0 && x < N && y >= 0 && y < N && maze[x][y] == 1;
}

bool solveMaze1(vector<vector<int>>& maze, vector<vector<int>>& sol, int x, int y, int N) {
    if (x == N - 1 && y == N - 1) {
        sol[x][y] = 1;
        return true;
    }
    if (isValid(maze, x, y, N)) {
        sol[x][y] = 1;
        if (solveMaze1(maze, sol, x + 1, y, N))
            return true;
        if (solveMaze1(maze, sol, x, y + 1, N))
            return true;
        sol[x][y] = 0;
        return false;
    }
    return false;
}

void solveMaze(vector<vector<int>>& maze, int N) {
    vector<vector<int>> sol(N, vector<int>(N, 0));  
    if (solveMaze1(maze, sol, 0, 0, N)) {
        for (int i = 0; i < N; i++) {
            for (int j = 0; j < N; j++) {
                cout << sol[i][j] << " ";
            }
            cout << endl;
        }
    } else {
        cout << "No solution exists!" << endl;
    }
}

int main() {
  int N;
  cout << "Enter the size of the maze ";
  cin >> N;
  cin.ignore();
  string input;
  cout << "Enter the maze as a string of 1's and 0's (without spaces): ";
  getline(cin, input);
  
  if (input.size() != N * N) {
      cout << "Invalid input size!" << endl;
      return 1;
  }

  vector<vector<int>> maze(N, vector<int>(N));
  int index = 0;
  for (int i = 0; i < N; i++) {
      for (int j = 0; j < N; j++) {
          maze[i][j] = input[index++] - '0';
      }
  }

  cout << "Solution:" << endl;
  solveMaze(maze, N);

  return 0;
}