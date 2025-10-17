#include <experimental/filesystem>
#include <iostream>
#include <string>

#include "encryption.h"
#include "key.h"

using namespace std;
namespace fs = std::experimental::filesystem;

int main() {
  string filename;
  char mode;

  cout << "Enter the filename (example: sample.txt): ";
  getline(cin >> ws, filename);

  if (!fs::exists(filename)) {
    cerr << "Error: File '" << filename << "' not found." << endl;
    cout << "Files in current folder:" << endl;
    for (const auto& entry : fs::directory_iterator(fs::current_path())) {
      if (fs::is_regular_file(entry.path())) {
        cout << " - " << entry.path().filename().string() << endl;
      }
    }
    return 1;
  }

  cout << "Encrypt (e) or Decrypt (d): ";
  cin >> mode;
  mode = tolower(mode);

  if (mode == 'e') {
    string key = generateKey();
    cout << "Generated key: " << key << endl;

    if (encryptFile(filename, true)) {
      cout << "Encryption completed successfully." << endl;
    } else {
      cerr << "Error: Unable to perform encryption." << endl;
    }
  } else if (mode == 'd') {
    if (encryptFile(filename, false)) {
      cout << "Decryption completed successfully." << endl;
    } else {
      cerr << "Error: Unable to perform decryption." << endl;
    }
  } else {
    cerr << "Error: Invalid mode selection. Use 'e' or 'd'." << endl;
  }

  return 0;
}
