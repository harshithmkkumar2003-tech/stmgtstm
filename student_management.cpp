#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <limits>
using namespace std;

struct Student {
    int rollNumber;
    string name;
    float marks;
};

const string FILE_NAME = "students.txt";

void saveStudents(const vector<Student>& students) {
    ofstream file(FILE_NAME);
    for (const Student& s : students) {
        file << s.rollNumber << '\n'
             << s.name << '\n'
             << s.marks << '\n';
    }
}

void loadStudents(vector<Student>& students) {
    ifstream file(FILE_NAME);
    Student s;

    while (file >> s.rollNumber) {
        file.ignore(numeric_limits<streamsize>::max(), '\n');
        getline(file, s.name);
        if (!(file >> s.marks)) {
            break;
        }
        file.ignore(numeric_limits<streamsize>::max(), '\n');
        students.push_back(s);
    }
}

int main() {
    vector<Student> students;
    int choice;

    loadStudents(students);

    do {
        cout << "\n===== STUDENT MANAGEMENT SYSTEM =====\n";
        cout << "1. Add Student\n";
        cout << "2. View All Students\n";
        cout << "3. Search Student\n";
        cout << "4. Update Student Marks\n";
        cout << "5. Delete Student\n";
        cout << "6. Exit\n";
        cout << "Enter your choice: ";

        if (!(cin >> choice)) {
            cout << "Please enter a valid number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        if (choice == 1) {
            Student s;

            cout << "Enter roll number: ";
            if (!(cin >> s.rollNumber)) {
                cout << "Invalid roll number.\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                continue;
            }

            bool duplicate = false;
            for (const Student& existing : students) {
                if (existing.rollNumber == s.rollNumber) {
                    duplicate = true;
                    break;
                }
            }

            if (duplicate) {
                cout << "That roll number already exists.\n";
                continue;
            }

            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Enter student name: ";
            getline(cin, s.name);

            cout << "Enter marks (0-100): ";
            if (!(cin >> s.marks) || s.marks < 0 || s.marks > 100) {
                cout << "Please enter marks between 0 and 100.\n";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                continue;
            }

            students.push_back(s);
            saveStudents(students);
            cout << "Student added successfully.\n";
        }
        else if (choice == 2) {
            if (students.empty()) {
                cout << "No student records found.\n";
            } else {
                for (const Student& s : students) {
                    cout << "\nRoll Number: " << s.rollNumber
                         << "\nName: " << s.name
                         << "\nMarks: " << s.marks << "\n";
                }
            }
        }
        else if (choice == 3) {
            int roll;
            cout << "Enter roll number to search: ";
            cin >> roll;

            bool found = false;
            for (const Student& s : students) {
                if (s.rollNumber == roll) {
                    cout << "Name: " << s.name << "\nMarks: " << s.marks << "\n";
                    found = true;
                    break;
                }
            }
            if (!found) cout << "Student not found.\n";
        }
        else if (choice == 4) {
            int roll;
            cout << "Enter roll number: ";
            cin >> roll;

            bool found = false;
            for (Student& s : students) {
                if (s.rollNumber == roll) {
                    cout << "Enter new marks (0-100): ";
                    if (!(cin >> s.marks) || s.marks < 0 || s.marks > 100) {
                        cout << "Please enter marks between 0 and 100.\n";
                        cin.clear();
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');
                        break;
                    }
                    saveStudents(students);
                    cout << "Marks updated successfully.\n";
                    found = true;
                    break;
                }
            }
            if (!found) cout << "Student not found or marks were invalid.\n";
        }
        else if (choice == 5) {
            int roll;
            cout << "Enter roll number to delete: ";
            cin >> roll;

            bool found = false;
            for (size_t i = 0; i < students.size(); ++i) {
                if (students[i].rollNumber == roll) {
                    students.erase(students.begin() + i);
                    saveStudents(students);
                    cout << "Student deleted successfully.\n";
                    found = true;
                    break;
                }
            }
            if (!found) cout << "Student not found.\n";
        }
        else if (choice == 6) {
            cout << "Thank you for using the Student Management System.\n";
        }
        else {
            cout << "Invalid choice. Please select 1 to 6.\n";
        }

    } while (choice != 6);

    return 0;
}
