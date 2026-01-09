#include <iostream>
using namespace std;

class Counter {
public:
  Counter() { maxCount = 9999; }

  Counter(int c) {
    if (c < 9999) {
      maxCount = c;
    } else {
      maxCount = 9999;
    }
  }

  void readEntry(string e) {
    if (e.length() > 2) {
      cout << "invalid string type" << endl;
    } else if (e.at(0) == 'a') {
      count += e.at(1) - '0';
    } else if (e.at(0) == 's') {
      count += 10 * (e.at(1) - '0');
    } else if (e.at(0) == 'd') {
      count += 100 * (e.at(1) - '0');
    } else if (e.at(0) == 'f') {
      count += 1000 * (e.at(1) - '0');
    } else if (e.at(0) == 'o') {
      if (count > maxCount) {
        cout << "There is overflow." << endl;
      } else {
        cout << "There is no overflow." << endl;
      }
    }
  }

  int getCount() { return count; }

  int getMaxCount() { return maxCount; }

private:
  int count = 0;
  int maxCount = 9999;
};

int main() {
  int maxCount;
  string entry;
  cout << "Please enter an integer amount less than 9999 to initialize the "
          "counter.\n";
  cin >> maxCount;
  Counter c1(maxCount);
  cout << "Maximum value of the counter is " << maxCount << ".\n";
  cout << "Current value of the counter is 0.\n";
  cout << "Enter a key: a (cents), s (dimes), d (dollars), f (tens of "
          "dollars), followed by 1-9, or o for overflow.\n";
  cin >> entry;
  c1.readEntry(entry);
  cin >> entry;
  c1.readEntry(entry);
  cin >> entry;
  c1.readEntry(entry);
  cin >> entry;
  c1.readEntry(entry);
  cin >> entry;
  c1.readEntry(entry);
  cout << "Current value of the counter is " << c1.getCount() << endl;
}