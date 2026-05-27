#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <vector>

using namespace std;

struct Student {
    int id;
    int rollNumber;
    float marks;
    string name;
};

vector<Student> loadFromFile() {
    vector<Student> students;
    ifstream inFile("students.txt");
    if (!inFile) {
        return students;
    }

    Student s;
    while (inFile >> s.id >> s.rollNumber >> s.marks) {
        inFile.ignore();
        getline(inFile, s.name);
        students.push_back(s);
    }
    inFile.close();
    return students;
}

void saveToFile(const vector<Student>& students) {
    ofstream outFile("students.txt", ios::trunc);
    for (const auto& s : students) {
        outFile << s.id << " " << s.rollNumber << " " << s.marks << " " << s.name << endl;
    }
    outFile.close();
}

void addStudent() {
    vector<Student> students = loadFromFile();
    Student s;

    cout << "\n=============================================" << endl;
    cout << "             ADD NEW STUDENT RECORD          " << endl;
    cout << "=============================================" << endl;
    cout << "Enter Student ID: ";
    cin >> s.id;
    
    for (const auto& student : students) {
        if (student.id == s.id) {
            cout << "\n Error: Student ID already exists!" << endl;
            return;
        }
    }

    cout << "Enter Roll Number: ";
    cin >> s.rollNumber;
    cout << "Enter Marks: ";
    cin >> s.marks;
    cin.ignore();
    cout << "Enter Student Name: ";
    getline(cin, s.name);

    students.push_back(s);
    saveToFile(students);
    cout << "\n Student Record Added Successfully!" << endl;
}

void displayStudents() {
    vector<Student> students = loadFromFile();
    if (students.empty()) {
        cout << "\n No records found! File is empty." << endl;
        return;
    }

    cout << "\n=============================================================" << endl;
    cout << "                      ALL STUDENT RECORDS                    " << endl;
    cout << "=============================================================" << endl;
    cout << left << setw(10) << "ID" << setw(15) << "Roll No" << setw(10) << "Marks" << "Name" << endl;
    cout << "-------------------------------------------------------------" << endl;

    for (const auto& s : students) {
        cout << left << setw(10) << s.id << setw(15) << s.rollNumber << setw(10) << s.marks << s.name << endl;
    }
    cout << "-------------------------------------------------------------" << endl;
}

void updateStudent() {
    vector<Student> students = loadFromFile();
    if (students.empty()) {
        cout << "\n No records found to update!" << endl;
        return;
    }

    int searchId;
    cout << "\nEnter Student ID to Update: ";
    cin >> searchId;

    bool found = false;
    for (auto& s : students) {
        if (s.id == searchId) {
            cout << "\n Record Found! Enter New Details:" << endl;
            cout << "Enter New Roll Number: ";
            cin >> s.rollNumber;
            cout << "Enter New Marks: ";
            cin >> s.marks;
            cin.ignore();
            cout << "Enter New Name: ";
            getline(cin, s.name);

            found = true;
            break;
        }
    }

    if (found) {
        saveToFile(students);
        cout << "\n Student Record Updated Successfully!" << endl;
    } else {
        cout << "\n Student with ID " << searchId << " not found!" << endl;
    }
}

void deleteStudent() {
    vector<Student> students = loadFromFile();
    if (students.empty()) {
        cout << "\n No records found to delete!" << endl;
        return;
    }

    int searchId;
    cout << "\nEnter Student ID to Delete: ";
    cin >> searchId;

    bool found = false;
    for (auto it = students.begin(); it != students.end(); ++it) {
        if (it->id == searchId) {
            students.erase(it);
            found = true;
            break;
        }
    }

    if (found) {
        saveToFile(students);
        cout << "\n Student Record Deleted Successfully!" << endl;
    } else {
        cout << "\n Student with ID " << searchId << " not found!" << endl;
    }
}

int main() {
    int choice;

    while (true) {
        cout << "\n========= STUDENT MANAGEMENT SYSTEM =========" << endl;
        cout << "1. Add Student Record" << endl;
        cout << "2. Display All Students" << endl;
        cout << "3. Update Student Record" << endl;
        cout << "4. Delete Student Record" << endl;
        cout << "5. Exit" << endl;
        cout << "=============================================" << endl;
        cout << "Enter your choice (1-5): ";
        cin >> choice;

        switch (choice) {
            case 1:
                addStudent();
                break;
            case 2:
                displayStudents();
                break;
            case 3:
                updateStudent();
                break;
            case 4:
                deleteStudent();
                break;
            case 5:
                cout << "\nThank you for using Student Management System! All data safely saved." << endl;
                return 0;
            default:
                cout << "\n Invalid choice! Please enter a number between 1 and 5." << endl;
        }
    }
    return 0;
}