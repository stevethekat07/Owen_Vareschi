#include "encryption.h"

#include <algorithm>
#include <fstream>
#include <iostream>
#include <string>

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
  }
  return encrypt ? baseShift : -baseShift;
}

void performCaesarCipher(string& content, int shift) {
  for (char& ch : content) {
    if (ch >= 32 && ch <= 126) {
      ch = static_cast<char>(32 + (ch - 32 + shift + 95) % 95);
    }
  }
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
    cerr << "Error: Could not open file\n";
    return false;
  }

  string content((istreambuf_iterator<char>(inFile)), {});
  inFile.close();

  int rule = 0;
  int shift = 0;

  if (encrypt) {
    KeyInfo keyInfo = generateKey();

    content.insert(content.begin(), static_cast<char>(keyInfo.rule));

    shift = getShiftForRule(keyInfo.rule, true);

    cout << "Encryption key:\n" << keyInfo.key << endl;
    cout << "Rule used: " << keyInfo.rule << endl;

  } else {
    if (content.empty()) {
      cerr << "Error: File too short\n";
      return false;
    }

    rule = static_cast<unsigned char>(content[0]);
    content.erase(content.begin());

    string userKey;
    cout << "Enter decryption key: ";
    cin >> userKey;

    if (detectRule(userKey) != rule) {
      cerr << "Error: Invalid key\n";
      return false;
    }

    shift = getShiftForRule(rule, false);
  }

  performCaesarCipher(content, shift);

  string outName = (encrypt ? "encrypted_" : "decrypted_") + filename;
  ofstream outFile(outName, ios::binary);
  outFile << content;
  outFile.close();

  return true;
}
