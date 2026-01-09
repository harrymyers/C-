#include <iostream>
using namespace std;
class Number {
public:
Number() { target = rand() % 900 + 100; }
int getNum() { return target; }
void analyzeGuess(int guess) {
int red = 0, yellow = 0, green = 0;
int targetCopy = target;
int guessCopy = guess;
int targetDigits[10] = {0};
int guessDigits[10] = {0};
for (int i = 1; i <= 3; i++) {
int targetDigit = targetCopy % 10;
int guessDigit = guessCopy % 10;
if (targetDigit == guessDigit) {
green++;
} else {
targetDigits[targetDigit]++;
guessDigits[guessDigit]++;
}
targetCopy /= 10;
guessCopy /= 10;
}
for (int i = 0; i < 10; ++i) {
yellow += min(targetDigits[i], guessDigits[i]);
}
red = 3 - green - yellow;
cout << "You have: " << red << " red, " << green << " green, " << yellow
<< " yellow\n";
}
private:
int target;
};
int main() {
int guess = 0;
Number secretNumber;
while (guess != secretNumber.getNum()) {
cout << "Enter your guess: ";
cin >> guess;
secretNumber.analyzeGuess(guess);
}
cout << "CONGRATULATIONS, YOU ARE CORRECT!!!!!!!!!!!!!!\n";
return 0;
}
