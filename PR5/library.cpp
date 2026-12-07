
#include <iostream>
#include <string>
using namespace std;

const int MAX_ITEMS = 100;

class LibraryItem {

private:
    string title;
    string author;
    string dueDate;

public:
    LibraryItem(string t, string a) {
        title = t;
        author = a;
        dueDate = "";
    }

    string getTitle() {
        return title;
    }

    string getAuthor() {
        return author;
    }

    string getDueDate() {
        return dueDate;
    }

    void setTitle(string t) {
        title = t;
    }

    void setAuthor(string a) {
        author = a;
    }

    void setDueDate(string d) {
        dueDate = d;
    }

    virtual void checkOut() = 0;
    virtual void returnItem() = 0;
    virtual void displayDetails() = 0;

    virtual ~LibraryItem() {
    }

protected:
    void issueItem() {
        if (dueDate != "") {
            throw "Item is already issued!";
        }

        cout << "Enter due date: ";
        cin >> dueDate;

        cout << "Item issued successfully!" << endl;
    }

    void receiveItem() {
        if (dueDate == "") {
            throw "Item is not issued!";
        }

        dueDate = "";

        cout << "Item returned successfully!" << endl;
    }

    void showDetails() {
        cout << "Title: " << title << endl;
        cout << "Author: " << author << endl;

        if (dueDate == "") {
            cout << "Status: Available" << endl;
        } else {
            cout << "Due Date: " << dueDate << endl;
        }
    }
};

class Book : public LibraryItem {

private:
    string isbn;

public:
    Book(string t, string a, string i) : LibraryItem(t, a) {
        isbn = i;
    }

    void checkOut() override {
        issueItem();
    }

    void returnItem() override {
        receiveItem();
    }

    void displayDetails() override {
        cout << "\nType: Book" << endl;
        showDetails();
        cout << "ISBN: " << isbn << endl;
    }
};

class DVD : public LibraryItem {

private:
    int duration;

public:
    DVD(string t, string a, int d) : LibraryItem(t, a) {
        duration = d;
    }

    void checkOut() override {
        issueItem();
    }

    void returnItem() override {
        receiveItem();
    }

    void displayDetails() override {
        cout << "\nType: DVD" << endl;
        showDetails();
        cout << "Duration: " << duration << " minutes" << endl;
    }
};

int main() {

    LibraryItem* libraryItems[MAX_ITEMS];

    string patrons[MAX_ITEMS];
    string borrowers[MAX_ITEMS];

    int count = 0;
    int members = 0;
    int choice = -1;

    do {
        cout << "\n===== Library Management System =====" << endl;
        cout << "1. Add Book" << endl;
        cout << "2. Add DVD" << endl;
        cout << "3. Display Items" << endl;
        cout << "4. Search Item" << endl;
        cout << "5. Register Patron" << endl;
        cout << "6. Check Out Item" << endl;
        cout << "7. Return Item" << endl;
        cout << "8. Remove Item" << endl;
        cout << "0. Exit" << endl;

        cout << "Enter your choice: ";
        cin >> choice;

        if (cin.eof()) {
            break;
        }

        try {

            if (cin.fail()) {
                throw "Invalid input!";
            }

            switch (choice) {

                case 1: {
                    string title, author, isbn;
                    int quantity;

                    cout << "Enter book title: ";
                    getline(cin >> ws, title);

                    cout << "Enter author: ";
                    getline(cin, author);

                    cout << "Enter ISBN: ";
                    cin >> isbn;

                    if (isbn.length() != 10 && isbn.length() != 13) {
                        throw "Invalid ISBN length!";
                    }

                    for (int i = 0; i < isbn.length(); i++) {
                        if (isbn[i] < '0' || isbn[i] > '9') {
                            if (isbn.length() == 10 && i == 9 && isbn[i] == 'X') {
                                continue;
                            }
                            throw "Invalid ISBN!";
                        }
                    }

                    cout << "Enter quantity: ";
                    cin >> quantity;

                    if (cin.fail() || quantity <= 0 || quantity > MAX_ITEMS - count) {
                        throw "Invalid quantity!";
                    }

                    for (int i = 0; i < quantity; i++) {
                        libraryItems[count] = new Book(title, author, isbn);
                        count++;
                    }

                    cout << "Book added successfully!" << endl;
                    break;
                }

                case 2: {
                    string title, author;
                    int duration;

                    if (count == MAX_ITEMS) {
                        throw "Library is full!";
                    }

                    cout << "Enter DVD title: ";
                    getline(cin >> ws, title);

                    cout << "Enter author: ";
                    getline(cin, author);

                    cout << "Enter duration: ";
                    cin >> duration;

                    if (cin.fail() || duration <= 0) {
                        throw "Invalid duration!";
                    }

                    libraryItems[count] = new DVD(title, author, duration);
                    count++;

                    cout << "DVD added successfully!" << endl;
                    break;
                }

                case 3: {
                    for (int i = 0; i < count; i++) {
                        cout << "\nItem Number: " << i + 1 << endl;
                        libraryItems[i]->displayDetails();

                        if (borrowers[i] != "") {
                            cout << "Borrower: " << borrowers[i] << endl;
                        }
                    }
                    break;
                }

                case 4: {
                    string search;
                    bool found = false;

                    cout << "Enter title to search: ";
                    getline(cin >> ws, search);

                    for (int i = 0; i < count; i++) {
                        if (libraryItems[i]->getTitle() == search) {
                            cout << "Item Number: " << i + 1 << endl;
                            libraryItems[i]->displayDetails();
                            found = true;
                        }
                    }

                    if (found == false) {
                        cout << "Item not found!" << endl;
                    }
                    break;
                }

                case 5: {
                    if (members == MAX_ITEMS) {
                        throw "Patron list is full!";
                    }

                    cout << "Enter patron name: ";
                    getline(cin >> ws, patrons[members]);

                    members++;

                    cout << "Patron ID: " << members << endl;
                    break;
                }

                case 6: {
                    int n, id;

                    cout << "Enter item number: ";
                    cin >> n;

                    if (cin.fail() || n < 1 || n > count) {
                        throw "Invalid item number!";
                    }

                    cout << "Enter patron ID: ";
                    cin >> id;

                    if (cin.fail() || id < 1 || id > members) {
                        throw "Invalid patron ID!";
                    }

                    libraryItems[n - 1]->checkOut();
                    borrowers[n - 1] = patrons[id - 1];

                    break;
                }

                case 7: {
                    int n;

                    cout << "Enter item number: ";
                    cin >> n;

                    if (cin.fail() || n < 1 || n > count) {
                        throw "Invalid item number!";
                    }

                    libraryItems[n - 1]->returnItem();
                    borrowers[n - 1] = "";

                    break;
                }

                case 8: {
                    int n;

                    cout << "Enter item number: ";
                    cin >> n;

                    if (cin.fail() || n < 1 || n > count) {
                        throw "Invalid item number!";
                    }

                    if (libraryItems[n - 1]->getDueDate() != "") {
                        throw "Return the item first!";
                    }

                    delete libraryItems[n - 1];

                    for (int i = n - 1; i < count - 1; i++) {
                        libraryItems[i] = libraryItems[i + 1];
                        borrowers[i] = borrowers[i + 1];
                    }

                    count--;
                    borrowers[count] = "";

                    cout << "Item removed successfully!" << endl;
                    break;
                }

                case 0: {
                    cout << "Thank you!" << endl;
                    break;
                }

                default: {
                    throw "Invalid choice!";
                }
            }

        } catch (const char* message) {
            cout << "Error: " << message << endl;
            cin.clear();
            cin.ignore(1000, '\n');
        } catch (...) {
            cout << "Something went wrong!" << endl;
        }

    } while (choice != 0);

    for (int i = 0; i < count; i++) {
        delete libraryItems[i];
    }

    return 0;
}
