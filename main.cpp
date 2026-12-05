// Student Management System
// Console-based, menu-driven, with persistent storage using file handling.

#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <iomanip>
#include <limits>
using namespace std;

const string FILE_NAME = "students.txt";

struct Student {
    int roll;
    string name;
    string branch;
    float cgpa;
};

// ---------- Input helpers ----------

int readInt(const string &prompt) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Please enter a number.\n";
    }
}

float readCgpa(const string &prompt) {
    float value;
    while (true) {
        cout << prompt;
        if (cin >> value && value >= 0.0f && value <= 10.0f) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid CGPA. Enter a value between 0 and 10.\n";
    }
}

string readLine(const string &prompt) {
    string s;
    while (true) {
        cout << prompt;
        getline(cin, s);
        if (!s.empty()) return s;
        cout << "Input cannot be empty.\n";
    }
}

// ---------- File handling ----------

// File format (one student per line): roll|name|branch|cgpa
vector<Student> loadStudents() {
    vector<Student> list;
    ifstream in(FILE_NAME);
    if (!in) return list; // file doesn't exist yet

    string line;
    while (getline(in, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        string roll, name, branch, cgpa;
        getline(ss, roll, '|');
        getline(ss, name, '|');
        getline(ss, branch, '|');
        getline(ss, cgpa, '|');
        try {
            list.push_back({stoi(roll), name, branch, stof(cgpa)});
        } catch (...) {
            // skip corrupted line
        }
    }
    return list;
}

bool saveStudents(const vector<Student> &list) {
    ofstream out(FILE_NAME, ios::trunc);
    if (!out) {
        cout << "Error: could not write to " << FILE_NAME << "\n";
        return false;
    }
    for (const auto &s : list)
        out << s.roll << '|' << s.name << '|' << s.branch << '|' << s.cgpa << '\n';
    return true;
}

int findIndex(const vector<Student> &list, int roll) {
    for (size_t i = 0; i < list.size(); i++)
        if (list[i].roll == roll) return (int)i;
    return -1;
}

// ---------- Operations ----------

void addStudent() {
    vector<Student> list = loadStudents();
    Student s;
    s.roll = readInt("Enter roll number: ");
    if (findIndex(list, s.roll) != -1) {
        cout << "A student with this roll number already exists.\n";
        return;
    }
    s.name = readLine("Enter name: ");
    // '|' is our field separator, so keep it out of the data
    for (char &c : s.name) if (c == '|') c = ' ';
    s.branch = readLine("Enter branch: ");
    for (char &c : s.branch) if (c == '|') c = ' ';
    s.cgpa = readCgpa("Enter CGPA (0-10): ");

    list.push_back(s);
    if (saveStudents(list)) cout << "Student added successfully.\n";
}

void displayStudents() {
    vector<Student> list = loadStudents();
    if (list.empty()) {
        cout << "No student records found.\n";
        return;
    }
    cout << "\n" << left << setw(10) << "Roll" << setw(25) << "Name"
         << setw(15) << "Branch" << "CGPA\n";
    cout << string(58, '-') << "\n";
    for (const auto &s : list)
        cout << left << setw(10) << s.roll << setw(25) << s.name
             << setw(15) << s.branch << fixed << setprecision(2) << s.cgpa << "\n";
    cout << "\nTotal records: " << list.size() << "\n";
}

void updateStudent() {
    vector<Student> list = loadStudents();
    int roll = readInt("Enter roll number to update: ");
    int idx = findIndex(list, roll);
    if (idx == -1) {
        cout << "Student not found.\n";
        return;
    }
    cout << "Updating " << list[idx].name << " (leave nothing blank)\n";
    list[idx].name = readLine("New name: ");
    for (char &c : list[idx].name) if (c == '|') c = ' ';
    list[idx].branch = readLine("New branch: ");
    for (char &c : list[idx].branch) if (c == '|') c = ' ';
    list[idx].cgpa = readCgpa("New CGPA (0-10): ");

    if (saveStudents(list)) cout << "Record updated successfully.\n";
}

void deleteStudent() {
    vector<Student> list = loadStudents();
    int roll = readInt("Enter roll number to delete: ");
    int idx = findIndex(list, roll);
    if (idx == -1) {
        cout << "Student not found.\n";
        return;
    }
    list.erase(list.begin() + idx);
    if (saveStudents(list)) cout << "Record deleted successfully.\n";
}

// ---------- Menu ----------

void showMenu() {
    cout << "\n===== Student Management System =====\n"
         << "1. Add Student\n"
         << "2. Display All Students\n"
         << "3. Update Student\n"
         << "4. Delete Student\n"
         << "5. Exit\n";
}

int main() {
    int choice;
    do {
        showMenu();
        choice = readInt("Enter your choice: ");
        switch (choice) {
            case 1: addStudent(); break;
            case 2: displayStudents(); break;
            case 3: updateStudent(); break;
            case 4: deleteStudent(); break;
            case 5: cout << "Goodbye!\n"; break;
            default: cout << "Invalid choice. Try again.\n";
        }
    } while (choice != 5);
    return 0;
}
