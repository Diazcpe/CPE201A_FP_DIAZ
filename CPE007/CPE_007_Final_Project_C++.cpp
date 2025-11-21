#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <iomanip>
#include <algorithm>
#include <cctype>
#include <cstdlib> // for system("pause")

using namespace std;

// ================== STRUCTS ==================
struct Book {
    string title, author, category;
    int id, copies, borrowed;
    double price;
};

struct BorrowedBook {
    int id;
    string borrower;
    int daysBorrowed;
};

// ================== GLOBALS ==================
const string DATA_FILE = "library_data.txt";
string adminPassword = "admin"; // default password
vector<Book> books;
vector<BorrowedBook> borrowedBooks;
const double PENALTY_RATE = 2.0; // pesos per late day

// ================== HELPERS ==================
string toLowerCase(const string &s) {
    string out = s;
    transform(out.begin(), out.end(), out.begin(), ::tolower);
    return out;
}

string encrypt(const string &text) {
    string result = text;
    for (char &c : result) c += 3;
    return result;
}

string decrypt(const string &text) {
    string result = text;
    for (char &c : result) c -= 3;
    return result;
}

// ================== FILE HANDLING ==================
void saveData() {
    ofstream fout(DATA_FILE.c_str());
    if (!fout) {
        cout << "Error saving data!\n";
        return;
    }

    fout << encrypt(adminPassword) << endl;
    fout << books.size() << endl;
    for (auto &b : books)
        fout << b.id << endl
             << b.title << endl
             << b.author << endl
             << b.category << endl
             << b.price << endl
             << b.copies << endl
             << b.borrowed << endl;

    fout << borrowedBooks.size() << endl;
    for (auto &bb : borrowedBooks)
        fout << bb.id << endl << bb.borrower << endl << bb.daysBorrowed << endl;

    fout.close();
}

void loadData() {
    ifstream fin(DATA_FILE.c_str());
    if (!fin) {
        cout << "No saved data found. Creating new file...\n";
        ofstream fout(DATA_FILE.c_str());
        fout << encrypt(adminPassword) << endl; // default password
        fout << 0 << endl; // no books
        fout << 0 << endl; // no borrowed records
        fout.close();
        return;
    }

    string encPass;
    getline(fin, encPass);
    adminPassword = decrypt(encPass);

    int n;
    fin >> n; fin.ignore();
    books.clear();
    for (int i = 0; i < n; ++i) {
        Book b;
        fin >> b.id; fin.ignore();
        getline(fin, b.title);
        getline(fin, b.author);
        getline(fin, b.category);
        fin >> b.price >> b.copies >> b.borrowed;
        fin.ignore();
        books.push_back(b);
    }

    int m;
    fin >> m; fin.ignore();
    borrowedBooks.clear();
    for (int i = 0; i < m; ++i) {
        BorrowedBook bb;
        fin >> bb.id; fin.ignore();
        getline(fin, bb.borrower);
        fin >> bb.daysBorrowed; fin.ignore();
        borrowedBooks.push_back(bb);
    }

    fin.close();
}

// ================== ADMIN FEATURES ==================
void addBook() {
    Book b;
    cout << "\nEnter Book ID: "; cin >> b.id; cin.ignore();
    cout << "Enter Title: "; getline(cin, b.title);
    cout << "Enter Author: "; getline(cin, b.author);
    cout << "Enter Category: "; getline(cin, b.category);
    cout << "Enter Price: "; cin >> b.price;
    cout << "Enter Copies: "; cin >> b.copies;
    b.borrowed = 0;
    books.push_back(b);
    saveData();
    cout << "Book added successfully!\n";
}

void displayBooks() {
    if (books.empty()) { cout << "No books available.\n"; return; }
    cout << "\n========== BOOK LIST ==========\n";
    cout << left << setw(6) << "ID"
         << setw(25) << "Title"
         << setw(20) << "Author"
         << setw(15) << "Category"
         << setw(?? << "Copies"
         << setw(10) << "Borrowed"
         << setw(10) << "Price" << endl;
    for (auto &b : books)
        cout << left << setw(6) << b.id
             << setw(25) << b.title
             << setw(20) << b.author
             << setw(15) << b.category
             << setw(?? << b.copies
             << setw(10) << b.borrowed
             << fixed << setprecision(2) << b.price << endl;
}

void searchBook() {
    string key;
    cout << "\nEnter title or author: ";
    cin.ignore();
    getline(cin, key);
    string lowKey = toLowerCase(key);

    bool found = false;
    for (auto &b : books) {
        if (toLowerCase(b.title).find(lowKey) != string::npos ||
            toLowerCase(b.author).find(lowKey) != string::npos) {
            cout << "ID: " << b.id << " | " << b.title << " by " << b.author
                 << " (" << b.copies - b.borrowed << " available)\n";
            found = true;
        }
    }
    if (!found) cout << "No match found.\n";
}

void deleteBook() {
    int id; cout << "\nEnter Book ID to delete: "; cin >> id;
    for (size_t i = 0; i < books.size(); ++i) {
        if (books[i].id == id) {
            books.erase(books.begin() + i);
            saveData();
            cout << "Book deleted.\n";
            return;
        }
    }
    cout << "Book not found.\n";
}

void changeAdminPassword() {
    string oldPass, newPass;
    cout << "\nEnter current password: "; cin >> oldPass;
    if (oldPass != adminPassword) { cout << "Wrong password!\n"; return; }
    cout << "Enter new password: "; cin >> newPass;
    adminPassword = newPass;
    saveData();
    cout << "Password updated successfully!\n";
}

// ================== USER FEATURES ==================
void borrowBook() {
    string name; int id, days;
    cout << "\nEnter your name: "; cin.ignore(); getline(cin, name);
    cout << "Enter Book ID to borrow: "; cin >> id;
    cout << "Enter days to borrow: "; cin >> days;

    for (auto &b : books) {
        if (b.id == id) {
            if (b.copies - b.borrowed > 0) {
                b.borrowed++;
                borrowedBooks.push_back({id, name, days});
                saveData();
                cout << "Book borrowed successfully!\n";
                return;
            } else {
                cout << "No available copies.\n";
                return;
            }
        }
    }
    cout << "Book not found.\n";
}

void returnBook() {
    string name; int id, lateDays;
    cout << "\nEnter your name: "; cin.ignore(); getline(cin, name);
    cout << "Enter Book ID to return: "; cin >> id;
    cout << "Enter late days (0 if on time): "; cin >> lateDays;

    for (size_t i = 0; i < borrowedBooks.size(); ++i) {
        if (borrowedBooks[i].id == id && borrowedBooks[i].borrower == name) {
            borrowedBooks.erase(borrowedBooks.begin() + i);
            for (auto &b : books)
                if (b.id == id) b.borrowed--;
            saveData();
            if (lateDays > 0)
                cout << "Penalty: ?" << (lateDays * PENALTY_RATE) << endl;
            else
                cout << "Returned on time. Thank you!\n";
            return;
        }
    }
    cout << "Record not found.\n";
}

// ================== MENUS ==================
void adminMenu() {
    while (true) {
        cout << "\n===== ADMIN MENU =====\n";
        cout << "1. Add Book\n2. Display Books\n3. Search Book\n4. Delete Book\n5. Change Password\n6. Back\nChoice: ";
        int choice; cin >> choice;
        switch (choice) {
            case 1: addBook(); break;
            case 2: displayBooks(); break;
            case 3: searchBook(); break;
            case 4: deleteBook(); break;
            case 5: changeAdminPassword(); break;
            case 6: return;
            default: cout << "Invalid choice.\n";
        }
    }
}

void userMenu() {
    while (true) {
        cout << "\n===== USER MENU =====\n";
        cout << "1. View Books\n2. Search Book\n3. Borrow Book\n4. Return Book\n5. Back\nChoice: ";
        int choice; cin >> choice;
        switch (choice) {
            case 1: displayBooks(); break;
            case 2: searchBook(); break;
            case 3: borrowBook(); break;
            case 4: returnBook(); break;
            case 5: return;
            default: cout << "Invalid choice.\n";
        }
    }
}

// ================== MAIN ==================
int main() {
    loadData();

    while (true) {
        cout << "\n===== LIBRARY SYSTEM =====\n";
        cout << "1. Admin\n2. User\n3. Exit\nChoice: ";
        int choice; cin >> choice;

        if (choice == 1) {
            string pass; cout << "Enter Admin Password: "; cin >> pass;
            if (pass == adminPassword) adminMenu();
            else cout << "Wrong password.\n";
        }
        else if (choice == 2) userMenu();
        else if (choice == 3) { saveData(); cout << "Data saved. Goodbye!\n"; break; }
        else cout << "Invalid choice.\n";
    }

    system("pause");
    return 0;
}
