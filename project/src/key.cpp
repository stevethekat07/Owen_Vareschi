#include "key.h"

#include <ctime>
#include <random>
#include <string>

using namespace std;

string generateKey() {
  static const string chars =
      "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
  static mt19937 rng(static_cast<unsigned int>(time(nullptr)));

  int length = 50;  // This is the length of the key
  string key = "";

  // this chunck of code is what makes sure it has il in it
  uniform_int_distribution<int> posDist(0, length - 2);
  int posIL = posDist(rng);

  uniform_int_distribution<int> charDist(0, chars.size() - 1);
  for (int i = 0; i < length; ++i) {
    if (i == posIL) {
      key += 'i';
    } else if (i == posIL + 1) {
      key += 'l';
    } else {
      char c;
      do {
        c = chars[charDist(rng)];
      } while (i > posIL + 1 &&
               c ==
                   'w');  // this is from another rule that no w can be after il
      key += c;
    }
  }

  return key;
}
