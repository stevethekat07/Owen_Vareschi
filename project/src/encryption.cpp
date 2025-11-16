#include "encryption.h"

#include <algorithm>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

#include "key.h"

using namespace std;

int getShiftForRule(int rule, bool encrypt) {
  int baseShift = 0;
  switch (rule) {
    case 1:
      baseShift = 3;
      break;
    case 2:
      baseShift = 5;
      break;
    case 3:
      baseShift = 7;
      break;
    default:
      baseShift = 0;
      break;
  }
  return encrypt ? baseShift : -baseShift;
}

bool performCaesarCipher(string& content, int shift) {
  for (char& ch : content) {
    if (ch >= 32 && ch <= 126) {
      ch = static_cast<char>(32 + (ch - 32 + shift + 95) % 95);
    }
  }
  return true;
}

int detectRule(const string& key) {
  if (key.find("il") != string::npos) return 1;
  if (key.find("ke") != string::npos) return 2;
  if (count(key.begin(), key.end(), 'v') == 3) return 3;
  return 0;
}

bool encryptFile(const string& filename, bool encrypt) {
  ifstream inFile(filename, ios::binary);
  if (!inFile) {
    cerr << "Error: Could not open file '" << filename << "'" << endl;
    return false;
  }

  string content((istreambuf_iterator<char>(inFile)), {});
  inFile.close();

  int shift = 0;

  if (encrypt) {
    KeyInfo keyInfo = generateKey();
    content = keyInfo.key + content;
    shift = getShiftForRule(keyInfo.rule, true);
    cout << "Rule used: " << keyInfo.rule << " with shift " << shift << endl;
  } else {
    if (content.size() < 50) {
      cerr << "Error: Cannot decrypt — file too short to contain a valid key."
           << endl;
      return false;
    }

    string keyPart = content.substr(0, 50);
    int rule = detectRule(keyPart);
    if (rule == 0) {
      cerr << "Error: Cannot decrypt — valid encryption key not found." << endl;
      return false;
    }

    shift = getShiftForRule(rule, false);
    cout << "Detected key rule: " << rule << " with shift " << shift << endl;

    content = content.substr(50);
  }

  performCaesarCipher(content, shift);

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
