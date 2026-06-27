#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
using namespace std;

// ─────────────────────────────────────────
//  Book Class
// ─────────────────────────────────────────
class Book {
private:
    int    bookId;
    string title;
    string author;
    string genre;
    int    totalCopies;
    int    availableCopies;

public:
    Book() {}
    Book(int id, string t, string a, string g, int copies)
        : bookId(id), title(t), author(a), genre(g),
          totalCopies(copies), availableCopies(copies) {}

    // Getters
    int    getId()        const { return bookId; }
    string getTitle()     const { return title; }
    string getAuthor()    const { return author; }
    string getGenre()     const { return genre; }
    int    getTotal()     const { return totalCopies; }
    int    getAvailable() const { return availableCopies; }

    // Setters
    void setAvailable(int a) { availableCopies = a; }

    bool issueBook() {
        if (availableCopies <= 0) { cout << "\n[ERROR] No copies available.\n"; return false; }
        availableCopies--;
        return true;
    }

    bool returnBook() {
        if (availableCopies >= totalCopies) { cout << "\n[ERROR] All copies already returned.\n"; return false; }
        availableCopies++;
        return true;
    }

    void display() const {
        cout << left
             << setw(6)  << bookId
             << setw(25) << title
             << setw(20) << author
             << setw(12) << genre
             << setw(7)  << totalCopies
             << availableCopies << "\n";
    }

    void writeToFile(ofstream& fout) const {
        fout << bookId          << "\n"
             << title           << "\n"
             << author          << "\n"
             << genre           << "\n"
             << totalCopies     << "\n"
             << availableCopies << "\n";
    }

    bool readFromFile(ifstream& fin) {
        if (!(fin >> bookId)) return false;
        fin.ignore();
        getline(fin, title);
        getline(fin, author);
        getline(fin, genre);
        fin >> totalCopies >> availableCopies;
        fin.ignore();
        return true;
    }
};

// ─────────────────────────────────────────
//  Member Class
// ─────────────────────────────────────────
class Member {
private:
    int    memberId;
    string name;
    string email;
    int    booksBorrowed;   // current count

public:
    Member() {}
    Member(int id, string n, string e)
        : memberId(id), name(n), email(e), booksBorrowed(0) {}

    int    getId()       const { return memberId; }
    string getName()     const { return name; }
    string getEmail()    const { return email; }
    int    getBorrowed() const { return booksBorrowed; }

    void setBorrowed(int b) { booksBorrowed = b; }

    void display() const {
        cout << left
             << setw(8)  << memberId
             << setw(22) << name
             << setw(28) << email
             << booksBorrowed << "\n";
    }

    void writeToFile(ofstream& fout) const {
        fout << memberId      << "\n"
             << name          << "\n"
             << email         << "\n"
             << booksBorrowed << "\n";
    }

    bool readFromFile(ifstream& fin) {
        if (!(fin >> memberId)) return false;
        fin.ignore();
        getline(fin, name);
        getline(fin, email);
        fin >> booksBorrowed;
        fin.ignore();
        return true;
    }
};

// ─────────────────────────────────────────
//  BorrowRecord Class
// ─────────────────────────────────────────
class BorrowRecord {
public:
    int    memberId;
    int    bookId;
    string memberName;
    string bookTitle;
    string issueDate;
    string returnDate;  // "Pending" if not returned
    bool   returned;

    BorrowRecord() {}
    BorrowRecord(int mId, int bId, string mName, string bTitle, string iDate)
        : memberId(mId), bookId(bId), memberName(mName),
          bookTitle(bTitle), issueDate(iDate), returnDate("Pending"), returned(false) {}

    void display() const {
        cout << left
             << setw(8)  << memberId
             << setw(20) << memberName
             << setw(6)  << bookId
             << setw(25) << bookTitle
             << setw(14) << issueDate
             << returnDate << "\n";
    }

    void writeToFile(ofstream& fout) const {
        fout << memberId   << "\n"
             << bookId     << "\n"
             << memberName << "\n"
             << bookTitle  << "\n"
             << issueDate  << "\n"
             << returnDate << "\n"
             << returned   << "\n";
    }

    bool readFromFile(ifstream& fin) {
        if (!(fin >> memberId)) return false;
        fin >> bookId;
        fin.ignore();
        getline(fin, memberName);
        getline(fin, bookTitle);
        getline(fin, issueDate);
        getline(fin, returnDate);
        fin >> returned;
        fin.ignore();
        return true;
    }
};

// ─────────────────────────────────────────
//  LibrarySystem Class
// ─────────────────────────────────────────
class LibrarySystem {
private:
    const string BOOK_FILE    = "books.txt";
    const string MEMBER_FILE  = "members.txt";
    const string BORROW_FILE  = "borrow_records.txt";

    void printLine() const { cout << string(70, '-') << "\n"; }

    // ── ID Generators ──
    int nextBookId() {
        ifstream fin(BOOK_FILE);
        int last = 100; Book tmp;
        while (tmp.readFromFile(fin)) last = tmp.getId();
        fin.close(); return last + 1;
    }

    int nextMemberId() {
        ifstream fin(MEMBER_FILE);
        int last = 2000; Member tmp;
        while (tmp.readFromFile(fin)) last = tmp.getId();
        fin.close(); return last + 1;
    }

    // ── Find Helpers ──
    bool findBook(int id, Book& result) {
        ifstream fin(BOOK_FILE); Book tmp;
        while (tmp.readFromFile(fin))
            if (tmp.getId() == id) { result = tmp; fin.close(); return true; }
        fin.close(); return false;
    }

    bool findMember(int id, Member& result) {
        ifstream fin(MEMBER_FILE); Member tmp;
        while (tmp.readFromFile(fin))
            if (tmp.getId() == id) { result = tmp; fin.close(); return true; }
        fin.close(); return false;
    }

    // ── Update Helpers ──
    void updateBook(const Book& updated) {
        ifstream fin(BOOK_FILE); ofstream fout("tmp_book.txt");
        Book tmp;
        while (tmp.readFromFile(fin))
            (tmp.getId() == updated.getId() ? updated : tmp).writeToFile(fout);
        fin.close(); fout.close();
        remove(BOOK_FILE.c_str()); rename("tmp_book.txt", BOOK_FILE.c_str());
    }

    void updateMember(const Member& updated) {
        ifstream fin(MEMBER_FILE); ofstream fout("tmp_mem.txt");
        Member tmp;
        while (tmp.readFromFile(fin))
            (tmp.getId() == updated.getId() ? updated : tmp).writeToFile(fout);
        fin.close(); fout.close();
        remove(MEMBER_FILE.c_str()); rename("tmp_mem.txt", MEMBER_FILE.c_str());
    }

public:

    // ══════════════════════════════════════
    //  BOOK OPERATIONS
    // ══════════════════════════════════════

    void addBook() {
        string title, author, genre; int copies;
        cout << "\n--- Add New Book ---\n";
        cin.ignore();
        cout << "Title   : "; getline(cin, title);
        cout << "Author  : "; getline(cin, author);
        cout << "Genre   : "; getline(cin, genre);
        cout << "Copies  : "; cin >> copies;

        int id = nextBookId();
        Book b(id, title, author, genre, copies);
        ofstream fout(BOOK_FILE, ios::app);
        b.writeToFile(fout); fout.close();
        cout << "\n[SUCCESS] Book added! Book ID: " << id << "\n";
    }

    void displayAllBooks() {
        ifstream fin(BOOK_FILE);
        if (!fin) { cout << "\n[INFO] No books found.\n"; return; }
        cout << "\n--- Book Catalogue ---\n";
        printLine();
        cout << left << setw(6) << "ID" << setw(25) << "Title"
             << setw(20) << "Author" << setw(12) << "Genre"
             << setw(7) << "Total" << "Available\n";
        printLine();
        Book b; int count = 0;
        while (b.readFromFile(fin)) { b.display(); count++; }
        fin.close();
        printLine();
        cout << "Total Books: " << count << "\n";
    }

    // ── Search by Title ──
    void searchByTitle() {
        string keyword; cin.ignore();
        cout << "\n--- Search by Title ---\n";
        cout << "Enter title keyword: "; getline(cin, keyword);

        ifstream fin(BOOK_FILE); Book b; bool found = false;
        printLine();
        cout << left << setw(6) << "ID" << setw(25) << "Title"
             << setw(20) << "Author" << setw(12) << "Genre"
             << setw(7) << "Total" << "Available\n";
        printLine();
        while (b.readFromFile(fin)) {
            string t = b.getTitle();
            // case-insensitive substring search
            string tl = t, kl = keyword;
            for (auto& c : tl) c = tolower(c);
            for (auto& c : kl) c = tolower(c);
            if (tl.find(kl) != string::npos) { b.display(); found = true; }
        }
        fin.close();
        if (!found) cout << "[INFO] No books found with that title.\n";
        printLine();
    }

    // ── Search by Author ──
    void searchByAuthor() {
        string keyword; cin.ignore();
        cout << "\n--- Search by Author ---\n";
        cout << "Enter author name: "; getline(cin, keyword);

        ifstream fin(BOOK_FILE); Book b; bool found = false;
        printLine();
        cout << left << setw(6) << "ID" << setw(25) << "Title"
             << setw(20) << "Author" << setw(12) << "Genre"
             << setw(7) << "Total" << "Available\n";
        printLine();
        while (b.readFromFile(fin)) {
            string a = b.getAuthor();
            string al = a, kl = keyword;
            for (auto& c : al) c = tolower(c);
            for (auto& c : kl) c = tolower(c);
            if (al.find(kl) != string::npos) { b.display(); found = true; }
        }
        fin.close();
        if (!found) cout << "[INFO] No books found by that author.\n";
        printLine();
    }

    // ══════════════════════════════════════
    //  MEMBER OPERATIONS
    // ══════════════════════════════════════

    void addMember() {
        string name, email; cin.ignore();
        cout << "\n--- Register New Member ---\n";
        cout << "Name  : "; getline(cin, name);
        cout << "Email : "; getline(cin, email);

        int id = nextMemberId();
        Member m(id, name, email);
        ofstream fout(MEMBER_FILE, ios::app);
        m.writeToFile(fout); fout.close();
        cout << "\n[SUCCESS] Member registered! Member ID: " << id << "\n";
    }

    void displayAllMembers() {
        ifstream fin(MEMBER_FILE);
        if (!fin) { cout << "\n[INFO] No members found.\n"; return; }
        cout << "\n--- Member List ---\n";
        printLine();
        cout << left << setw(8) << "Mem ID" << setw(22) << "Name"
             << setw(28) << "Email" << "Books Borrowed\n";
        printLine();
        Member m; int count = 0;
        while (m.readFromFile(fin)) { m.display(); count++; }
        fin.close(); printLine();
        cout << "Total Members: " << count << "\n";
    }

    // ══════════════════════════════════════
    //  ISSUE & RETURN
    // ══════════════════════════════════════

    void issueBook() {
        int memberId, bookId; string date;
        cout << "\n--- Issue Book ---\n";
        cout << "Enter Member ID : "; cin >> memberId;
        cout << "Enter Book ID   : "; cin >> bookId;
        cin.ignore();
        cout << "Issue Date (DD/MM/YYYY): "; getline(cin, date);

        Member mem; Book bk;
        if (!findMember(memberId, mem)) { cout << "\n[ERROR] Member not found.\n"; return; }
        if (!findBook(bookId, bk))      { cout << "\n[ERROR] Book not found.\n";   return; }

        if (!bk.issueBook()) return;

        mem.setBorrowed(mem.getBorrowed() + 1);
        updateBook(bk);
        updateMember(mem);

        BorrowRecord rec(memberId, bookId, mem.getName(), bk.getTitle(), date);
        ofstream fout(BORROW_FILE, ios::app);
        rec.writeToFile(fout); fout.close();

        cout << "\n[SUCCESS] Book \"" << bk.getTitle()
             << "\" issued to " << mem.getName() << "\n";
    }

    void returnBook() {
        int memberId, bookId; string date;
        cout << "\n--- Return Book ---\n";
        cout << "Enter Member ID : "; cin >> memberId;
        cout << "Enter Book ID   : "; cin >> bookId;
        cin.ignore();
        cout << "Return Date (DD/MM/YYYY): "; getline(cin, date);

        Member mem; Book bk;
        if (!findMember(memberId, mem)) { cout << "\n[ERROR] Member not found.\n"; return; }
        if (!findBook(bookId, bk))      { cout << "\n[ERROR] Book not found.\n";   return; }

        // Update borrow record
        ifstream fin(BORROW_FILE); ofstream fout("tmp_borrow.txt");
        BorrowRecord rec; bool found = false;
        while (rec.readFromFile(fin)) {
            if (!rec.returned && rec.memberId == memberId && rec.bookId == bookId && !found) {
                rec.returnDate = date;
                rec.returned   = true;
                found          = true;
            }
            rec.writeToFile(fout);
        }
        fin.close(); fout.close();
        remove(BORROW_FILE.c_str()); rename("tmp_borrow.txt", BORROW_FILE.c_str());

        if (!found) { cout << "\n[ERROR] No active borrow record found.\n"; return; }

        bk.returnBook();
        mem.setBorrowed(mem.getBorrowed() - 1);
        updateBook(bk);
        updateMember(mem);

        cout << "\n[SUCCESS] Book \"" << bk.getTitle() << "\" returned by "
             << mem.getName() << "\n";
    }

    // ══════════════════════════════════════
    //  BORROW RECORDS
    // ══════════════════════════════════════

    void displayBorrowRecords() {
        ifstream fin(BORROW_FILE);
        if (!fin) { cout << "\n[INFO] No borrow records found.\n"; return; }
        cout << "\n--- Borrow Records ---\n";
        printLine();
        cout << left << setw(8) << "Mem ID" << setw(20) << "Member"
             << setw(6) << "BkID" << setw(25) << "Book Title"
             << setw(14) << "Issue Date" << "Return Date\n";
        printLine();
        BorrowRecord rec;
        while (rec.readFromFile(fin)) rec.display();
        fin.close(); printLine();
    }

    // ══════════════════════════════════════
    //  MENU
    // ══════════════════════════════════════
    void showMenu() {
        cout << "\n";
        printLine();
        cout << "           LIBRARY MANAGEMENT SYSTEM\n";
        printLine();
        cout << "  --- Book Operations ---\n"
             << "  1. Add Book\n"
             << "  2. Display All Books\n"
             << "  3. Search Book by Title\n"
             << "  4. Search Book by Author\n"
             << "  --- Member Operations ---\n"
             << "  5. Register Member\n"
             << "  6. Display All Members\n"
             << "  --- Borrow / Return ---\n"
             << "  7. Issue Book\n"
             << "  8. Return Book\n"
             << "  9. View Borrow Records\n"
             << " 10. Exit\n";
        printLine();
        cout << "  Enter your choice: ";
    }

    void run() {
        int choice;
        do {
            showMenu();
            cin >> choice;
            switch (choice) {
                case 1:  addBook();              break;
                case 2:  displayAllBooks();      break;
                case 3:  searchByTitle();        break;
                case 4:  searchByAuthor();       break;
                case 5:  addMember();            break;
                case 6:  displayAllMembers();    break;
                case 7:  issueBook();            break;
                case 8:  returnBook();           break;
                case 9:  displayBorrowRecords(); break;
                case 10: cout << "\nGoodbye! Happy Reading!\n"; break;
                default: cout << "\n[ERROR] Invalid choice. Try again.\n";
            }
        } while (choice != 10);
    }
};

// ─────────────────────────────────────────
//  Entry Point
// ─────────────────────────────────────────
int main() {
    LibrarySystem lib;
    lib.run();
    return 0;
}
