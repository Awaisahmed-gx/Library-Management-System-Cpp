#include <iostream>
#include <string>
using namespace std;

// Global Arrays to store data
int bookIDs[100];
string bookTitles[100];
string bookAuthors[100];
bool bookIssued[100];
int bookCount = 0;

int studentIDs[100];
string studentNames[100];
int studentIssuedBookID[100];
int studentCount = 0;

// ----------------------------
// SAFE INPUT FUNCTION
// ----------------------------
bool safeInput(int &x) {
    cin >> x;
    if (!cin) {                // wrong input
        cin.clear();           // fix input error
        cin.ignore(1000, '\n'); // remove wrong characters
        return false;
    }
    return true;
}

// ============================================
// Add Book
// ============================================
void addBook() {
    cout << "\n--- Add New Book ---\n";

    int newBookID;

    cout << "Enter Book ID: ";
    if (!safeInput(newBookID)) {
        cout << "Invalid input! Please enter numbers only.\n";
        return;
    }
    cin.ignore();

    // ? Check if Book ID already exists
    for (int i = 0; i < bookCount; i++) {
        if (bookIDs[i] == newBookID) {
            cout << "Book ID already exists! Please use a unique ID.\n";
            return;
        }
    }

    // ? Store the unique ID
    bookIDs[bookCount] = newBookID;

    cout << "Enter Book Title: ";
    getline(cin, bookTitles[bookCount]);

    cout << "Enter Author Name: ";
    getline(cin, bookAuthors[bookCount]);

    bookIssued[bookCount] = false;
    bookCount++;

    cout << "Book added successfully!\n";
}


// ============================================
// Display All Books
// ============================================
void displayAllBooks() {
    cout << "\n--- All Books in Library ---\n";

    if (bookCount == 0) {
        cout << "No books in library!\n";
        return;
    }

    for (int i = 0; i < bookCount; i++) {
        cout << "ID: " << bookIDs[i]
             << " | Title: " << bookTitles[i]
             << " | Author: " << bookAuthors[i]
             << " | Status: " << (bookIssued[i] ? "Issued" : "Available") << endl;
    }
}

// ============================================
// Add Student
// ============================================
void addStudent() {
cout << "\n--- Add New Student ---\n";


int id;
cout << "Enter Student ID: ";
if (!safeInput(id)) {
    cout << "Invalid input! Please enter numbers only.\n";
    return;
}

// Check if ID already exists
for (int i = 0; i < studentCount; i++) {
    if (studentIDs[i] == id) {
        cout << "This Student ID already exists! Please use a different ID.\n";
        return;
    }
}

studentIDs[studentCount] = id;
cin.ignore();

cout << "Enter Student Name: ";
getline(cin, studentNames[studentCount]);

studentIssuedBookID[studentCount] = -1;
studentCount++;

cout << "Student added successfully!\n";


}


// ============================================
// Display All Students
// ============================================
void displayAllStudents() {
    cout << "\n--- All Students ---\n";

    if (studentCount == 0) {
        cout << "No students registered!\n";
        return;
    }

    for (int i = 0; i < studentCount; i++) {
        cout << "Student ID: " << studentIDs[i]
             << " | Name: " << studentNames[i];

        if (studentIssuedBookID[i] != -1) {
            cout << " | Issued Book ID: " << studentIssuedBookID[i];
        } else {
            cout << " | No book issued";
        }
        cout << endl;
    }
}

// ============================================
// Search Book Function (NEW)
// ============================================
void searchBook() {
    cout << "\n--- Search Book ---\n";

    string query;
    cout << "Enter book title or author keyword: ";
    cin.ignore();
    getline(cin, query);

    bool found = false;

    for (int i = 0; i < bookCount; i++) {
        if (bookTitles[i].find(query) != -1 ||
            bookAuthors[i].find(query) != -1) {

            cout << "\nBook Found:\n";
            cout << "ID: " << bookIDs[i]
                 << " | Title: " << bookTitles[i]
                 << " | Author: " << bookAuthors[i];
                string status;

            if (bookIssued[i] == 1)
                 status = "Issued";
            else
                status = "Available";

            cout << " | Status: " << status << endl;


            found = true;
        }
    }

    if (!found) {
        cout << "No matching books found!\n";
    }
}

// ============================================
// Issue Book
// ============================================
void issueBook() {
    int bookID, studentID;

    cout << "\n--- Issue Book ---\n";

    cout << "Enter Student ID: ";
    if (!safeInput(studentID)) {
        cout << "Invalid input!\n";
        return;
    }

    cout << "Enter Book ID: ";
    if (!safeInput(bookID)) {
        cout << "Invalid input!\n";
        return;
    }

    // Find student
    int studentIndex = -1;
    for (int i = 0; i < studentCount; i++) {
        if (studentIDs[i] == studentID) {
            studentIndex = i;
            break;
        }
    }

    // Find book
    int bookIndex = -1;
    for (int i = 0; i < bookCount; i++) {
        if (bookIDs[i] == bookID) {
            bookIndex = i;
            break;
        }
    }

    if (studentIndex == -1) {
        cout << "Student not found!\n";
        return;
    }

    if (bookIndex == -1) {
        cout << "Book not found!\n";
        return;
    }

    if (bookIssued[bookIndex]) {
        cout << "Book already issued!\n";
        return;
    }

    if (studentIssuedBookID[studentIndex] != -1) {
        cout << "Student already has a book!\n";
        return;
    }

    bookIssued[bookIndex] = true;
    studentIssuedBookID[studentIndex] = bookID;

    cout << "Book issued successfully!\n";
}

// ============================================
// Return Book
// ============================================
void returnBook() {
    int studentID;

    cout << "\n--- Return Book ---\n";

    cout << "Enter Student ID: ";
    if (!safeInput(studentID)) {
        cout << "Invalid input!\n";
        return;
    }

    int studentIndex = -1;
    for (int i = 0; i < studentCount; i++) {
        if (studentIDs[i] == studentID) {
            studentIndex = i;
            break;
        }
    }

    if (studentIndex == -1) {
        cout << "Student not found!\n";
        return;
    }

    if (studentIssuedBookID[studentIndex] == -1) {
        cout << "Student has no book to return!\n";
        return;
    }

    int bookID = studentIssuedBookID[studentIndex];

    for (int i = 0; i < bookCount; i++) {
        if (bookIDs[i] == bookID) {
            bookIssued[i] = false;
            break;
        }
    }

    studentIssuedBookID[studentIndex] = -1;
    cout << "Book returned successfully!\n";
}

// ============================================
// View Issued Books
// ============================================
void viewIssuedBooks() {
    cout << "\n--- All Issued Books ---\n";

    bool anyIssued = false;

    for (int i = 0; i < studentCount; i++) {
        if (studentIssuedBookID[i] != -1) {
            cout << "\nStudent: " << studentNames[i]
                 << " (ID: " << studentIDs[i] << ")" << endl;

            for (int j = 0; j < bookCount; j++) {
                if (bookIDs[j] == studentIssuedBookID[i]) {
                    cout << "  Borrowed Book: " << bookTitles[j]
                         << " (Book ID: " << bookIDs[j] << ")\n";
                    break;
                }
            }

            anyIssued = true;
        }
    }

    if (!anyIssued) {
        cout << "No books are currently issued!\n";
    }
}

// ============================================
// Sample Data
// ============================================
void initializeData() {
    bookIDs[0] = 101;
    bookTitles[0] = "C++ Programming";
    bookAuthors[0] = "Bjarne Stroustrup";
    bookIssued[0] = false;

    bookIDs[1] = 102;
    bookTitles[1] = "Data Structures";
    bookAuthors[1] = "Robert Lafore";
    bookIssued[1] = false;

    bookIDs[2] = 103;
    bookTitles[2] = "Algorithms";
    bookAuthors[2] = "Thomas Cormen";
    bookIssued[2] = false;

    bookCount = 3;

    studentIDs[0] = 1;
    studentNames[0] = "Alice Johnson";
    studentIssuedBookID[0] = -1;

    studentIDs[1] = 2;
    studentNames[1] = "Bob Smith";
    studentIssuedBookID[1] = -1;

    studentIDs[2] = 3;
    studentNames[2] = "Charlie Brown";
    studentIssuedBookID[2] = -1;

    studentCount = 3;
}

// ============================================
// MAIN MENU
// ============================================
int main() {
    initializeData();

    int choice;

    while (true) {
        cout << "\n=============================\n";
        cout << " LIBRARY MANAGEMENT SYSTEM\n";
        cout << "=============================\n";
        cout << "1. Add Book\n";
        cout << "2. Display All Books\n";
        cout << "3. Search Book\n";   // NEW
        cout << "4. Add Student\n";
        cout << "5. Display All Students\n";
        cout << "6. Issue Book\n";
        cout << "7. Return Book\n";
        cout << "8. View Issued Books\n";
        cout << "9. Exit\n";
        cout << "=============================\n";
        cout << "Enter your choice: ";

        if (!safeInput(choice)) {
            cout << "Invalid input! Please enter a number.\n";
            continue;
        }

        switch (choice) {
        case 1: addBook(); break;
        case 2: displayAllBooks(); break;
        case 3: searchBook(); break;
        case 4: addStudent(); break;
        case 5: displayAllStudents(); break;
        case 6: issueBook(); break;
        case 7: returnBook(); break;
        case 8: viewIssuedBooks(); break;
        case 9:
            cout << "Thanks for using the system!\n";
            return 0;
        default:
            cout << "Invalid choice!\n";
        }
    }
}

