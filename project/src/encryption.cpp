#include "encryption.h"

#include <cctype>
#include <fstream>
#include <iostream>

using namespace std;

bool performCaesarCipher(string& content, bool encrypt) {
  int shift = encrypt ? 3 : -3;

  for (char& ch : content) {
    if (isalpha(ch)) {
      char base = isupper(ch) ? 'A' : 'a';
      ch = static_cast<char>((ch - base + shift + 26) % 26 + base);
    }
  }

  return true;
}

bool encryptFile(const string& filename, bool encrypt) {
  ifstream inFile(filename, ios::binary);
  if (!inFile) {
    cerr << "Error: Could not open file '" << filename << "'" << endl;
    return false;
  }

  string content((istreambuf_iterator<char>(inFile)), {});
  inFile.close();

  performCaesarCipher(content, encrypt);

  string outName = (encrypt ? "encrypted_" : "decrypted_") + filename;
  ofstream outFile(outName, ios::binary);
  if (!outFile) {
    cerr << "Error: Could not write to file '" << outName << "'" << endl;
    return false;
  }

  outFile << content;
  outFile.close();

  return true;
}
