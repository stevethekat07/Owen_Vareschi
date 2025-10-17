#include "encryption.h"

#include <fstream>
#include <iostream>
#include <string>

#include "key.h"

using namespace std;

bool performCaesarCipher(string& content, bool encrypt) {
  int shift = encrypt ? 3 : -3;

  for (char& ch : content) {
    // This is what shifts the letters
    if (ch >= 32 && ch <= 126) {
      ch = static_cast<char>(32 + (ch - 32 + shift + 95) % 95);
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

  if (encrypt) {
    string key = generateKey();
    content = key + content;
  } else {
    if (content.size() >= 50) {
      string shiftedKey = content.substr(0, 50);

      // this shifts the key back to be able to find the il
      for (char& ch : shiftedKey) {
        if (ch >= 32 && ch <= 126)
          ch = static_cast<char>(32 + (ch - 32 - 3 + 95) % 95);
      }

      if (shiftedKey.find("il") == string::npos) {
        cerr << "Error: Cannot decrypt." << endl;
        return false;
      }

      // removes the key so it doesnt come up when you decrypt it
      content = content.substr(50);
    } else {
      cerr << "Error: Cannot decrypt." << endl;
      return false;
    }
  }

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
