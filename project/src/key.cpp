#include "key.h"

#include <algorithm>
#include <ctime>
#include <random>
#include <string>
#include <vector>

using namespace std;

static const string chars =
    "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789";
static mt19937 rng(static_cast<unsigned int>(time(nullptr)));
static int length = 50;

// il rule aka #1
void applyRuleIL(string& key) {
  key = string(length, '\0');
  uniform_int_distribution<int> posDist(0, length - 2);
  int pos = posDist(rng);
  key[pos] = 'I';
  key[pos + 1] = 'L';

  uniform_int_distribution<int> charDist(0, chars.size() - 1);
  for (int i = 0; i < length; ++i) {
    if (key[i] == '\0') {
      char c;
      do {
        c = chars[charDist(rng)];
      } while (c == 'K' || c == 'E' || c == 'V');
      key[i] = c;
    }
  }
}

// KE rule aka #2
void applyRuleKE(string& key) {
  key = string(length, '\0');
  uniform_int_distribution<int> posDist(0, length - 2);
  int pos = posDist(rng);
  key[pos] = 'K';
  key[pos + 1] = 'E';

  uniform_int_distribution<int> charDist(0, chars.size() - 1);
  for (int i = 0; i < length; ++i) {
    if (key[i] == '\0') {
      char c;
      do {
        c = chars[charDist(rng)];
      } while (c == 'I' || c == 'L' || c == 'V');
      key[i] = c;
    }
  }
}

// v rule aka #3
void applyRule3V(string& key) {
  key = string(length, '\0');
  vector<int> usedPositions;
  while (usedPositions.size() < 3) {
    uniform_int_distribution<int> posDist(0, length - 1);
    int p = posDist(rng);
    if (find(usedPositions.begin(), usedPositions.end(), p) ==
        usedPositions.end()) {
      key[p] = 'V';
      usedPositions.push_back(p);
    }
  }

  uniform_int_distribution<int> charDist(0, chars.size() - 1);
  for (int i = 0; i < length; ++i) {
    if (key[i] == '\0') {
      char c;
      do {
        c = chars[charDist(rng)];
      } while (c == 'V' || c == 'I' || c == 'L' || c == 'K' || c == 'E');
      key[i] = c;
    }
  }
}

KeyInfo generateKey() {
  KeyInfo info;
  uniform_int_distribution<int> ruleDist(1, 3);
  info.rule = ruleDist(rng);

  switch (info.rule) {
    case 1:
      applyRuleIL(info.key);
      break;
    case 2:
      applyRuleKE(info.key);
      break;
    case 3:
      applyRule3V(info.key);
      break;
  }

  return info;
}
//