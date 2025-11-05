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
    cerr << "Error: File '" << filename << "' not found.\n";
    cout << "Files in current folder:\n";
    for (const auto& entry : fs::directory_iterator(fs::current_path())) {
      if (fs::is_regular_file(entry.path()))
        cout << " - " << entry.path().filename().string() << '\n';
    }
    return 1;
  }

  cout << "Encrypt (e) or Decrypt (d): ";
  cin >> mode;
  mode = tolower(mode);

  if (mode == 'e') {
    if (encryptFile(filename, true))
      cout << "Encryption completed successfully.\n";
  } else if (mode == 'd') {
    if (encryptFile(filename, false))
      cout << "Decryption completed successfully.\n";
  } else {
    cerr << "Error: Invalid mode selection. Use 'e' or 'd'.\n";
  }

  return 0;
}
//