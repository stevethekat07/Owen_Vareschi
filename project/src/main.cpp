#include <filesystem>  // C++17 needed for directory listing
#include <iostream>
#include <string>

#include "encryption.h"

using namespace std;
namespace fs = std::filesystem;

int main() {
  string filename;
  char mode;

  cout << "Enter the filename (example: sample.txt): ";
  getline(cin >> ws, filename);

  // Check if file exists in current directory
  if (!fs::exists(filename)) {
    cerr << "Error: File '" << filename << "' not found in current directory."
         << endl;
    cout << "Files available in current folder:" << endl;
    for (const auto& entry : fs::directory_iterator(fs::current_path())) {
      if (entry.is_regular_file()) {
        cout << " - " << entry.path().filename().string() << endl;
      }
    }
    return 1;
  }

  cout << "Encrypt (e) or Decrypt (d): ";
  cin >> mode;
  mode = tolower(mode);

  if (mode == 'e') {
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
    cerr << "Error: Invalid mode selection. Use 'e' for encryption or 'd' for "
            "decryption."
         << endl;
  }

  return 0;
}
