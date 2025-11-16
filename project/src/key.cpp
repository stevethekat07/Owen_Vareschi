#include "key.h"

#include <algorithm>
#include <random>
#include <string>
#include <vector>

using namespace std;

static const string chars =
    "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
static mt19937 rng(static_cast<unsigned int>(time(nullptr)));
static int length = 50;

// Rule 1: contains "il"
void applyRuleIL(string& key) {
  key = string(length, '\0');
  uniform_int_distribution<int> posDist(0, length - 2);
  int pos = posDist(rng);
  key[pos] = 'i';
  key[pos + 1] = 'l';

  uniform_int_distribution<int> charDist(0, chars.size() - 1);
  for (int i = 0; i < length; ++i) {
    if (key[i] == '\0') {
      char c;
      do {
        c = chars[charDist(rng)];
      } while (c == 'e' || c == 'v' || (i < length - 1 && key[i] == 'i'));
      key[i] = c;
    }
  }
}

// Rule 2: contains "ke"
void applyRuleKE(string& key) {
  key = string(length, '\0');
  uniform_int_distribution<int> posDist(0, length - 2);
  int pos = posDist(rng);
  key[pos] = 'k';
  key[pos + 1] = 'e';

  uniform_int_distribution<int> charDist(0, chars.size() - 1);
  for (int i = 0; i < length; ++i) {
    if (key[i] == '\0') {
      char c;
      do {
        c = chars[charDist(rng)];
      } while (c == 'i' || c == 'l' || c == 'v');
      key[i] = c;
    }
  }
}

// Rule 3: exactly 3 'v's
void applyRule3V(string& key) {
  key = string(length, '\0');
  vector<int> usedPositions;
  uniform_int_distribution<int> posDist(0, length - 1);
  while (usedPositions.size() < 3) {
    int p = posDist(rng);
    if (find(usedPositions.begin(), usedPositions.end(), p) ==
        usedPositions.end()) {
      key[p] = 'v';
      usedPositions.push_back(p);
    }
  }

  uniform_int_distribution<int> charDist(0, chars.size() - 1);
  for (int i = 0; i < length; ++i) {
    if (key[i] == '\0') {
      char c;
      do {
        c = chars[charDist(rng)];
      } while (c == 'v' || c == 'i' || c == 'l' || c == 'e' || c == 'k');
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
