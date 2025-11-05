#include "encryption.h"

#include <algorithm>
#include <fstream>
#include <iostream>
#include <map>
#include <vector>

#include "key.h"

using namespace std;

// for the rules
static const map<int, int> ruleShifts = {{1, 3}, {2, 5}, {3, 7}};

int getShiftForRule(int rule, bool encrypt) {
  auto it = ruleShifts.find(rule);
  int shift = (it != ruleShifts.end()) ? it->second : 3;  // default to 3
  return encrypt ? shift : -shift;
}

void performCaesarCipher(string& content, int shift) {
  for (char& ch : content) {
    if (ch >= 32 && ch <= 126) {
      ch = static_cast<char>(32 + (ch - 32 + shift + 95) % 95);
    }
  }
}

// This stores the dect patterns in vectorpairs
static const vector<pair<string, int>> detectionPatterns = {{"IL", 1},
                                                            {"KE", 2}};

// rule detect
int detectRule(const string& key) {
  for (const auto& pattern : detectionPatterns) {
    if (key.find(pattern.first) != string::npos) {
      return pattern.second;
    }
  }

  // V rule aka # 3
  if (count(key.begin(), key.end(), 'V') == 3) {
    return 3;
  }

  return 1;
}

// encryption history
static vector<string> encryptionHistory;

bool encryptFile(const string& filename, bool encrypt) {
  ifstream inFile(filename, ios::binary);
  if (!inFile) {
    cerr << "Error: Could not open file '" << filename << "'\n";
    return false;
  }

  string content((istreambuf_iterator<char>(inFile)), {});
  inFile.close();

  int shift = 0;
  string finalContent;

  if (encrypt) {
    KeyInfo keyInfo = generateKey();
    shift = getShiftForRule(keyInfo.rule, true);
    cout << "Rule used: " << keyInfo.rule << " with shift " << shift << endl;

    // pefrom the file shift
    performCaesarCipher(content, shift);
    finalContent = keyInfo.key + content;

    // history log
    encryptionHistory.push_back("Encrypted: " + filename + " with rule " +
                                to_string(keyInfo.rule));
  } else {
    if (content.size() < 50) {
      cerr << "Error: Cannot decrypt.\n";
      return false;
    }
    string keyPart = content.substr(0, 50);
    int rule = detectRule(keyPart);
    shift = getShiftForRule(rule, false);
    cout << "Detected key rule: " << rule << " with shift " << shift << endl;

    content = content.substr(50);
    performCaesarCipher(content, shift);
    finalContent = content;

    encryptionHistory.push_back("Decrypted: " + filename + " with rule " +
                                to_string(rule));
  }

  string outName = (encrypt ? "encrypted_" : "decrypted_") + filename;
  ofstream outFile(outName, ios::binary);
  if (!outFile) {
    cerr << "Error: Could not write to file '" << outName << "'\n";
    return false;
  }

  outFile << finalContent;
  outFile.close();

  return true;
}

void printHistory() {
  cout << "\n=== Encryption History ===" << endl;
  for (size_t i = 0; i < encryptionHistory.size(); ++i) {
    cout << i + 1 << ". " << encryptionHistory[i] << endl;
  }
}
//