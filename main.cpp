#include <iostream>
#include <sstream>
#include <string>
#include <vector>
using namespace std;

struct Book {
    int id;
    string title, author;
    bool available = true;
};

bool readNumber(const string& prompt, int& value) {
    cout << prompt;
    string line;
    if (!getline(cin, line)) return false;
    istringstream input(line);
    char extra;
    if (!(input >> value) || (input >> extra) || value < 0) {
        cout << "Invalid number.\n";
        return false;
    }
    return true;
}

bool readId(int& id) {
    if (!readNumber("Book ID: ", id)) return false;
    if (id > 0) return true;
    cout << "ID must be positive.\n";
    return false;
}

Book* findBook(vector<Book>& books, int id) {
    for (Book& book : books)
        if (book.id == id) return &book;
    return nullptr;
}

void addBook(vector<Book>& books) {
    Book book;
    if (!readId(book.id)) return;
    if (findBook(books, book.id)) {
        cout << "Duplicate ID.\n";
        return;
    }
    cout << "Title: ";
    if (!getline(cin, book.title)) return;
    cout << "Author: ";
    if (!getline(cin, book.author)) return;
    if (book.title.find_first_not_of(" \t") == string::npos ||
        book.author.find_first_not_of(" \t") == string::npos) {
        cout << "Title and author are required.\n";
        return;
    }
    books.push_back(book);
    cout << "Book added.\n";
}

void printBook(const Book& book) {
    cout << book.id << " | " << book.title << " | " << book.author
         << " | " << (book.available ? "Available" : "Issued") << '\n';
}

void searchBook(vector<Book>& books) {
    int id;
    if (!readId(id)) return;
    Book* book = findBook(books, id);
    if (book) printBook(*book);
    else cout << "Book not found.\n";
}

void displayBooks(const vector<Book>& books) {
    if (books.empty()) cout << "No books yet.\n";
    for (const Book& book : books) printBook(book);
}

void changeStatus(vector<Book>& books, bool issue) {
    int id;
    if (!readId(id)) return;
    Book* book = findBook(books, id);
    if (!book) {
        cout << "Book not found.\n";
        return;
    }
    if (book->available != issue) {
        cout << (issue ? "Already issued.\n" : "Already available.\n");
        return;
    }
    book->available = !issue;
    cout << (issue ? "Book issued.\n" : "Book returned.\n");
}

int main() {
    vector<Book> books;
    while (cin) {
        cout << "\nLibrary Manager\n1. Add book\n2. Display all\n";
        cout << "3. Search by ID\n";
        cout << "4. Issue book\n5. Return book\n";
        cout << "0. Exit\n";
        int choice;
        if (!readNumber("Choice: ", choice)) continue;
        switch (choice) {
            case 0: return 0;
            case 1: addBook(books); break;
            case 2: displayBooks(books); break;
            case 3: searchBook(books); break;
            case 4: changeStatus(books, true); break;
            case 5: changeStatus(books, false); break;
            default: cout << "Invalid choice.\n";
        }
    }
}
