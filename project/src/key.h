#ifndef KEY_H
#define KEY_H

#include <string>

struct KeyInfo {
  std::string key;
  int rule;
};

KeyInfo generateKey();

#endif
//