#ifndef ENCRYPTION_H
#define ENCRYPTION_H

#include <string>

#include "key.h"
//
bool encryptFile(const std::string& filename, bool encrypt);
void printHistory();

#endif