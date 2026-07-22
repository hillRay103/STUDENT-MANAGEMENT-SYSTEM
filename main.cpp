#include <iostream>
#include <fstream>
#include <sstream>
using namespace std;

const int NUM_SUBJECTS = 5;
const string SUBJECTS[NUM_SUBJECTS] = { "Programming Fundamentals", "Calculus", "Physics", "ICT", "English" };
const int MAX_RECORDS = 100;

// Function declarations
void displayMainMenu();
void adminMenu();
void teacherMenu();
void studentMenu(int studentID);
bool authenticateAdmin();
bool authenticateTeacher();
void addTeacher();
void deleteTeacher();
void addStudent();
void deleteStudent();
void calculateCGPA(int studentID);
void averageCGPA();
void listPassedStudents();
void listFailedStudents();
void enterMarks(int studentID);
void viewGrades(int studentID);
void viewCGPA(int studentID);
void loadTeachers(string teachers[][3], int& count);
void saveTeachers(string teachers[][3], int count);
void loadStudents(string students[][4], int& count);
void saveStudents(string students[][4], int count);

int main() {
    int role;
    cout << "Welcome to the Student Management System\n";
    do {
        displayMainMenu();
        cin >> role;
        switch (role) {
        case 1:
            if (authenticateAdmin()) {
                adminMenu();
            }
            else {
                cout << "Authentication failed! Access denied.\n";
            }
            break;
        case 2:
            if (authenticateTeacher()) {
                teacherMenu();
            }
            else {
                cout << "Authentication failed! Access denied.\n";
            }
            break;
        case 3:
            int studentID;
            cout << "Enter your Student ID: ";
            cin >> studentID;
            studentMenu(studentID);
            break;
        case 4:
            cout << "Exiting the system. Have a great day!\n";
            break;
        default:
            cout << "Invalid role selected! Please try again.\n";
        }
    } while (role != 4);
    return 0;
}

void displayMainMenu() {
    cout << "\n==============================\n";
    cout << "       Student Management System\n";
    cout << "==============================\n";
    cout << "1. Admin Login\n";
    cout << "2. Teacher Login\n";
    cout << "3. Student Login\n";
    cout << "4. Exit\n";
    cout << "Select your role: ";
}

bool authenticateAdmin() {
    string username, password;
    cout << "Enter admin username: ";
    cin >> username;
    cout << "Enter admin password: ";
    cin >> password;
    ifstream credFile("admin_credentials.txt");
    if (!credFile) {
        cerr << "Error opening admin credentials file!" << endl;
        return false;
    }
    string fileUsername, filePassword;
    bool authenticated = false;
    while (credFile >> fileUsername >> filePassword) {
        if (username == fileUsername && password == filePassword) {
            authenticated = true;
            break;
        }
    }
    credFile.close();
    return authenticated;
}

void adminMenu() {
    int choice;
    do {
        cout << "\n[Admin Panel]\n";
        cout << "1. Add Teacher\n";
        cout << "2. Remove Teacher\n";
        cout << "3. Return to Main Menu\n";
        cout << "Enter your choice: ";
        cin >> choice;
        switch (choice) {
        case 1:
            addTeacher();
            break;
        case 2:
            deleteTeacher();
            break;
        case 3:
            cout << "Returning to the main menu...\n";
            break;
        default:
            cout << "Invalid option. Please try again.\n";
        }
    } while (choice != 3);
}

void addTeacher() {
    string teachers[MAX_RECORDS][3];
    int count = 0;
    loadTeachers(teachers, count);

    if (count >= MAX_RECORDS) {
        cout << "Error: Maximum teacher limit reached.\n";
        return;
    }

    string id, name, subject;
    cout << "Enter Teacher ID: ";
    cin >> id;
    cout << "Enter Teacher Name: ";
    cin.ignore();
    getline(cin, name);
    cout << "Enter Subject: ";
    getline(cin, subject);

    teachers[count][0] = id;
    teachers[count][1] = name;
    teachers[count][2] = subject;
    count++;

    saveTeachers(teachers, count);
    cout << "Teacher added successfully!\n";
}

void deleteTeacher() {
    string teachers[MAX_RECORDS][3];
    int count = 0;
    loadTeachers(teachers, count);

    string id;
    cout << "Enter Teacher ID to remove: ";
    cin >> id;
    bool found = false;

    for (int i = 0; i < count; i++) {
        if (teachers[i][0] == id) {
            for (int j = i; j < count - 1; j++) {
                teachers[j][0] = teachers[j + 1][0];
                teachers[j][1] = teachers[j + 1][1];
                teachers[j][2] = teachers[j + 1][2];
            }
            count--;
            found = true;
            break;
        }
    }

    if (found) {
        saveTeachers(teachers, count);
        cout << "Teacher removed successfully!\n";
    }
    else {
        cout << "Teacher ID not found in records.\n";
    }
}

void loadTeachers(string teachers[][3], int& count) {
    ifstream inFile("teachers.txt");
    if (!inFile) {
        cerr << "Error opening teachers file!" << endl;
        return;
    }
    count = 0;
    while (inFile >> teachers[count][0] >> teachers[count][1] >> teachers[count][2]) {
        count++;
    }
    inFile.close();
}

void saveTeachers(string teachers[][3], int count) {
    ofstream outFile("teachers.txt");
    if (!outFile) {
        cerr << "Error opening teachers file for writing!" << endl;
        return;
    }
    for (int i = 0; i < count; i++) {
        outFile << teachers[i][0] << " " << teachers[i][1] << " " << teachers[i][2] << endl;
    }
    outFile.close();
}

bool authenticateTeacher() {
    string username, password;
    cout << "Enter teacher username: ";
    cin >> username;
    cout << "Enter teacher password: ";
    cin >> password;
    ifstream credFile("credentials.txt");
    if (!credFile) {
        cerr << "Error opening credentials file!" << endl;
        return false;
    }
    string fileUsername, filePassword;
    bool authenticated = false;
    while (credFile >> fileUsername >> filePassword) {
        if (username == fileUsername && password == filePassword) {
            authenticated = true;
            break;
        }
    }
    credFile.close();
    return authenticated;
}

void teacherMenu() {
    int choice, studentID;
    do {
        cout << "\n[Teacher Panel]\n";
        cout << "1. Add Student\n";
        cout << "2. Remove Student\n";
        cout << "3. Enter Marks\n";
        cout << "4. Calculate CGPA\n";
        cout << "5. Calculate Average CGPA\n";
        cout << "6. List Passed Students\n";
        cout << "7. List Failed Students\n";
        cout << "8. Return to Main Menu\n";
        cout << "Enter your choice: ";
        cin >> choice;
        switch (choice) {
        case 1:
            addStudent();
            break;
        case 2:
            deleteStudent();
            break;
        case 3:
            cout << "Enter student ID to enter marks: ";
            cin >> studentID;
            enterMarks(studentID);
            break;
        case 4:
            cout << "Enter student ID to calculate CGPA: ";
            cin >> studentID;
            calculateCGPA(studentID);
            break;
        case 5:
            averageCGPA();
            break;
        case 6:
            listPassedStudents();
            break;
        case 7:
            listFailedStudents();
            break;
        case 8:
            cout << "Returning to the main menu...\n";
            break;
        default:
            cout << "Invalid option. Please try again.\n";
        }
    } while (choice != 8);
}

void addStudent() {
    string students[MAX_RECORDS][4];
    int count = 0;
    loadStudents(students, count);

    if (count >= MAX_RECORDS) {
        cout << "Error: Maximum student limit reached.\n";
        return;
    }

    string id, name, cls;
    cout << "Enter Student ID: ";
    cin >> id;
    cout << "Enter Student Name: ";
    cin.ignore();
    getline(cin, name);
    cout << "Enter Class: ";
    getline(cin, cls);

    students[count][0] = id;
    students[count][1] = name;
    students[count][2] = cls;
    students[count][3] = "0.0"; // Initial CGPA is 0.0
    count++;

    saveStudents(students, count);
    cout << "Student added successfully!\n";
}

void deleteStudent() {
    string students[MAX_RECORDS][4];
    int count = 0;
    loadStudents(students, count);

    string id;
    cout << "Enter Student ID to remove:" << endl;
    cin >> id;
    bool found = false;

    for (int i = 0; i < count; i++) {
        if (students[i][0] == id) {
            for (int j = i; j < count - 1; j++) {
                students[j][0] = students[j + 1][0];
                students[j][1] = students[j + 1][1];
                students[j][2] = students[j + 1][2];
                students[j][3] = students[j + 1][3];
            }
            count--;
            found = true;
            break;
        }
    }

    if (found) {
        saveStudents(students, count);
        cout << "Student removed successfully!\n";
    }
    else {
        cout << "Student ID not found in records.\n";
    }
}

void loadStudents(string students[][4], int& count) {
    ifstream inFile("students.txt");
    if (!inFile) {
        cerr << "Error opening students file!" << endl;
        return;
    }
    count = 0;
    while (inFile >> students[count][0] >> students[count][1] >> students[count][2] >> students[count][3]) {
        count++;
    }
    inFile.close();
}

void saveStudents(string students[][4], int count) {
    ofstream outFile("students.txt");
    if (!outFile) {
        cerr << "Error opening students file for writing!" << endl;
        return;
    }
    for (int i = 0; i < count; i++) {
        outFile << students[i][0] << " " << students[i][1] << " " << students[i][2] << " " << students[i][3] << endl;
    }
    outFile.close();
}

void calculateCGPA(int studentID) {
    ifstream inFile("students.txt");
    if (!inFile) {
        cerr << "Error opening file!" << endl;
        return;
    }
    ofstream tempFile("temp.txt");
    if (!tempFile) {
        cerr << "Error creating temp file!" << endl;
        return;
    }
    string line;
    bool found = false;
    while (getline(inFile, line)) {
        istringstream iss(line);
        int id;
        iss >> id;
        if (id == studentID) {
            found = true;
            int grades[NUM_SUBJECTS];
            int grade, numGrades = 0;
            while (iss >> grade && numGrades < NUM_SUBJECTS) {
                grades[numGrades++] = grade;
            }
            double cgpa = 0;
            for (int i = 0; i < numGrades; i++) {
                cgpa += grades[i];
            }
            cgpa /= numGrades;
            tempFile << id;
            for (int i = 0; i < numGrades; i++) {
                tempFile << " " << grades[i];
            }
            tempFile << " " << cgpa << endl;
        }
        else {
            tempFile << line << endl;
        }
    }
    inFile.close();
    tempFile.close();
    if (found) {
        remove("students.txt");
        rename("temp.txt", "students.txt");
    }
    else {
        cerr << "Student ID not found!" << endl;
        remove("temp.txt");
    }
}

void averageCGPA() {
    ifstream inFile("students.txt");
    if (!inFile) {
        cerr << "Error opening file!" << endl;
        return;
    }
    double totalCGPA = 0;
    int count = 0;
    string line;
    while (getline(inFile, line)) {
        istringstream iss(line);
        int studentID;
        double cgpa;
        iss >> studentID;
        for (int i = 0; i < NUM_SUBJECTS; i++) {
            int dummy;
            iss >> dummy;
        }
        iss >> cgpa;
        totalCGPA += cgpa;
        count++;
    }
    inFile.close();
    if (count == 0) {
        cout << "No students found!" << endl;
    }
    else {
        cout << "Average CGPA: " << totalCGPA / count << endl;
    }
}

void listPassedStudents() {
    ifstream inFile("students.txt");
    if (!inFile) {
        cerr << "Error opening file!" << endl;
        return;
    }
    string line;
    cout << "Passed Students (CGPA >= 2.0):\n";
    while (getline(inFile, line)) {
        istringstream iss(line);
        int studentID;
        double cgpa;
        iss >> studentID;
        for (int i = 0; i < NUM_SUBJECTS; i++) {
            int dummy;
            iss >> dummy;
        }
        iss >> cgpa;
        if (cgpa >= 2.0) {
            cout << "Student ID: " << studentID << ", CGPA: " << cgpa << endl;
        }
    }
    inFile.close();
}

void listFailedStudents() {
    ifstream inFile("students.txt");
    if (!inFile) {
        cerr << "Error opening file!" << endl;
        return;
    }
    string line;
    cout << "Failed Students (CGPA < 2.0):\n";
    while (getline(inFile, line)) {
        istringstream iss(line);
        int studentID;
        double cgpa;
        iss >> studentID;
        for (int i = 0; i < NUM_SUBJECTS; i++) {
            int dummy;
            iss >> dummy;
        }
        iss >> cgpa;
        if (cgpa < 2.0) {
            cout << "Student ID: " << studentID << ", CGPA: " << cgpa << endl;
        }
    }
    inFile.close();
}

void enterMarks(int studentID) {
    ifstream inFile("students.txt");
    if (!inFile) {
        cerr << "Error opening file!" << endl;
        return;
    }
    ofstream tempFile("temp.txt");
    if (!tempFile) {
        cerr << "Error creating temp file!" << endl;
        return;
    }
    string line;
    bool found = false;
    while (getline(inFile, line)) {
        istringstream iss(line);
        int id;
        iss >> id;
        if (id == studentID) {
            found = true;
            int marks[NUM_SUBJECTS];
            cout << "Enter marks for the following subjects:\n";
            for (int i = 0; i < NUM_SUBJECTS; i++) {
                cout << SUBJECTS[i] << ": ";
                cin >> marks[i];
            }
            tempFile << id;
            for (int i = 0; i < NUM_SUBJECTS; i++) {
                tempFile << " " << marks[i];
            }
            tempFile << endl;
            cout << "Updated marks for Student ID " << id << ":\n";
            for (int i = 0; i < NUM_SUBJECTS; i++) {
                cout << SUBJECTS[i] << ": " << marks[i] << endl;
            }
        }
        else {
            tempFile << line << endl;
        }
    }
    inFile.close();
    tempFile.close();
    if (found) {
        remove("students.txt");
        rename("temp.txt", "students.txt");
    }
    else {
        cerr << "Student ID not found!" << endl;
        remove("temp.txt");
    }
}

void viewGrades(int studentID) {
    ifstream inFile("students.txt");
    if (!inFile) {
        cerr << "Error opening file!" << endl;
        return;
    }
    string line;
    bool found = false;
    while (getline(inFile, line)) {
        istringstream iss(line);
        int id;
        iss >> id;
        if (id == studentID) {
            found = true;
            cout << "Grades for student ID " << id << ":\n";
            int grade;
            for (int i = 0; i < NUM_SUBJECTS; i++) {
                iss >> grade;
                cout << SUBJECTS[i] << ": " << grade << endl;
            }
            break;
        }
    }
    inFile.close();
    if (!found) {
        cerr << "Student ID not found!" << endl;
    }
}

void viewCGPA(int studentID) {
    ifstream inFile("students.txt");
    if (!inFile) {
        cerr << "Error opening file!" << endl;
        return;
    }
    string line;
    bool found = false;
    while (getline(inFile, line)) {
        istringstream iss(line);
        int id;
        iss >> id;
        if (id == studentID) {
            found = true;
            for (int i = 0; i < NUM_SUBJECTS; i++) {
                int dummy;
                iss >> dummy;
            }
            double cgpa;
            iss >> cgpa;
            cout << "CGPA for student ID " << id << ": " << cgpa << endl;
            break;
        }
    }
    inFile.close();
    if (!found) {
        cerr << "Student ID not found!" << endl;
    }
}
void studentMenu(int studentID) {
    int choice;
    do {
        cout << "\n[Student Panel]\n";
        cout << "1. View Grades\n";
        cout << "2. View CGPA\n";
        cout << "3. Return to Main Menu\n";
        cout << "Enter your choice: ";
        cin >> choice;
        switch (choice) {
        case 1:
            viewGrades(studentID);
            break;
        case 2:
            viewCGPA(studentID);
            break;
        case 3:
            cout << "Returning to the main menu...\n";
            break;
        default:
            cout << "Invalid option. Please try again.\n";
        }
    } while (choice != 3);
}


