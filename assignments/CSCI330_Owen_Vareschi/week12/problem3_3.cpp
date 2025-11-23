#include <iostream>
#include <map>
#include <set>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

struct Book {
  std::string title;
  std::string author;
  std::string category;
  bool isAvailable = true;
};

class Library {
 private:
  std::map<std::string, Book> books;
  std::unordered_set<std::string> authors;
  std::set<std::string> categories;
  std::unordered_map<std::string, std::string> checkedOut;

 public:
  void addBook(const std::string& isbn, const std::string& title,
               const std::string& author, const std::string& category) {
    books[isbn] = {title, author, category, true};
    authors.insert(author);
    categories.insert(category);
  }

  void checkOutBook(const std::string& isbn, const std::string& borrower) {
    auto it = books.find(isbn);
    if (it != books.end() && it->second.isAvailable) {
      it->second.isAvailable = false;
      checkedOut[isbn] = borrower;
      std::cout << "Book \"" << it->second.title << "\" checked out by "
                << borrower << "\n";
    } else {
      std::cout << "Book not available or ISBN not found.\n";
    }
  }

  void returnBook(const std::string& isbn) {
    auto it = books.find(isbn);
    if (it != books.end() && !it->second.isAvailable) {
      it->second.isAvailable = true;
      checkedOut.erase(isbn);
      std::cout << "Book \"" << it->second.title << "\" returned.\n";
    } else {
      std::cout << "Book was not checked out or ISBN not found.\n";
    }
  }

  std::vector<Book> findBooksByAuthor(const std::string& author) const {
    std::vector<Book> result;
    for (const auto& [isbn, book] : books) {
      if (book.author == author) {
        result.push_back(book);
      }
    }
    return result;
  }

  void listCategories() const {
    std::cout << "Categories:\n";
    for (const auto& category : categories) {
      std::cout << "- " << category << "\n";
    }
  }

  void showCheckedOutBooks() const {
    std::cout << "Checked Out Books:\n";
    for (const auto& [isbn, borrower] : checkedOut) {
      const Book& book = books.at(isbn);
      std::cout << "\"" << book.title << "\" by " << book.author
                << " borrowed by " << borrower << "\n";
    }
  }
};

int main() {
  Library lib;

  lib.addBook("978-0135166307", "Effective C++", "Scott Meyers", "Programming");
  lib.addBook("978-0596009205", "Head First Java", "Kathy Sierra",
              "Programming");
  lib.addBook("978-0439064873", "Harry Potter and the Chamber of Secrets",
              "J.K. Rowling", "Fantasy");
  lib.addBook("978-0439136365", "Harry Potter and the Prisoner of Azkaban",
              "J.K. Rowling", "Fantasy");
  lib.checkOutBook("978-0135166307", "Alice");
  lib.checkOutBook("978-0439064873", "Bob");

  std::cout << "\n";

  lib.showCheckedOutBooks();
  std::cout << "\n";

  lib.returnBook("978-0439064873");
  std::cout << "\n";

  lib.showCheckedOutBooks();
  std::cout << "\n";

  auto jkBooks = lib.findBooksByAuthor("J.K. Rowling");
  std::cout << "Books by J.K. Rowling:\n";
  for (const auto& book : jkBooks) {
    std::cout << "- " << book.title << " (" << book.category << ")\n";
  }
  std::cout << "\n";

  lib.listCategories();

  return 0;
}
