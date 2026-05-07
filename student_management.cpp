#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <iomanip>
#include <limits>
#include <algorithm>

// ─────────────────────────────────────────────
//  Data model
// ─────────────────────────────────────────────
struct Student {
    int    id;
    std::string name;
    int    age;
    std::string course;
    double gpa;
};

// ─────────────────────────────────────────────
//  Constants
// ─────────────────────────────────────────────
const std::string DATA_FILE = "students.dat";
const char        DELIM     = '|';

// ─────────────────────────────────────────────
//  Utility helpers
// ─────────────────────────────────────────────

// Clear the input buffer after a bad read
void clearInput() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

// Read a non-empty trimmed string from stdin
std::string readString(const std::string& prompt) {
    std::string value;
    while (true) {
        std::cout << prompt;
        std::getline(std::cin, value);
        // trim leading/trailing spaces
        size_t start = value.find_first_not_of(" \t");
        size_t end   = value.find_last_not_of(" \t");
        if (start != std::string::npos) {
            value = value.substr(start, end - start + 1);
        } else {
            value.clear();
        }
        if (!value.empty()) return value;
        std::cout << "  [!] Input cannot be empty. Try again.\n";
    }
}

// Read a positive integer from stdin
int readInt(const std::string& prompt, int minVal = 1, int maxVal = INT_MAX) {
    int value;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value && value >= minVal && value <= maxVal) {
            clearInput();
            return value;
        }
        std::cout << "  [!] Please enter a valid integer";
        if (maxVal != INT_MAX)
            std::cout << " (" << minVal << "-" << maxVal << ")";
        std::cout << ".\n";
        clearInput();
    }
}

// Read a GPA (0.0 – 4.0) from stdin
double readGPA(const std::string& prompt) {
    double value;
    while (true) {
        std::cout << prompt;
        if (std::cin >> value && value >= 0.0 && value <= 4.0) {
            clearInput();
            return value;
        }
        std::cout << "  [!] GPA must be between 0.0 and 4.0.\n";
        clearInput();
    }
}

// ─────────────────────────────────────────────
//  File I/O
// ─────────────────────────────────────────────

// Serialize one student to a single CSV-like line
std::string serialize(const Student& s) {
    std::ostringstream oss;
    oss << s.id    << DELIM
        << s.name  << DELIM
        << s.age   << DELIM
        << s.course << DELIM
        << std::fixed << std::setprecision(2) << s.gpa;
    return oss.str();
}

// Deserialize one line back to a Student; returns false on parse error
bool deserialize(const std::string& line, Student& s) {
    std::istringstream iss(line);
    std::string token;
    try {
        if (!std::getline(iss, token, DELIM)) return false;
        s.id = std::stoi(token);
        if (!std::getline(iss, s.name, DELIM))   return false;
        if (!std::getline(iss, token, DELIM))     return false;
        s.age = std::stoi(token);
        if (!std::getline(iss, s.course, DELIM))  return false;
        if (!std::getline(iss, token, DELIM))     return false;
        s.gpa = std::stod(token);
    } catch (...) {
        return false;
    }
    return true;
}

// Load all students from file
std::vector<Student> loadAll() {
    std::vector<Student> students;
    std::ifstream file(DATA_FILE);
    if (!file.is_open()) return students;   // first run – file doesn't exist yet

    std::string line;
    while (std::getline(file, line)) {
        if (line.empty()) continue;
        Student s;
        if (deserialize(line, s))
            students.push_back(s);
    }
    return students;
}

// Persist all students to file (overwrites)
bool saveAll(const std::vector<Student>& students) {
    std::ofstream file(DATA_FILE, std::ios::trunc);
    if (!file.is_open()) {
        std::cerr << "  [!] Error: Could not open data file for writing.\n";
        return false;
    }
    for (const auto& s : students)
        file << serialize(s) << '\n';
    return true;
}

// Generate the next unique ID (max existing ID + 1)
int nextID(const std::vector<Student>& students) {
    int maxID = 0;
    for (const auto& s : students)
        if (s.id > maxID) maxID = s.id;
    return maxID + 1;
}

// ─────────────────────────────────────────────
//  Display helpers
// ─────────────────────────────────────────────

void printHeader() {
    std::cout << "\n"
              << std::left
              << std::setw(6)  << "ID"
              << std::setw(22) << "Name"
              << std::setw(6)  << "Age"
              << std::setw(20) << "Course"
              << std::setw(6)  << "GPA"
              << "\n"
              << std::string(60, '-') << "\n";
}

void printStudent(const Student& s) {
    std::cout << std::left
              << std::setw(6)  << s.id
              << std::setw(22) << s.name
              << std::setw(6)  << s.age
              << std::setw(20) << s.course
              << std::fixed << std::setprecision(2) << s.gpa
              << "\n";
}

// ─────────────────────────────────────────────
//  Menu operations
// ─────────────────────────────────────────────

// 1. Add a new student
void addStudent() {
    std::cout << "\n=== Add New Student ===\n";
    auto students = loadAll();

    Student s;
    s.id     = nextID(students);
    s.name   = readString("  Name   : ");
    s.age    = readInt("  Age    : ", 5, 120);
    s.course = readString("  Course : ");
    s.gpa    = readGPA("  GPA    : ");

    students.push_back(s);
    if (saveAll(students))
        std::cout << "  [✓] Student added successfully (ID: " << s.id << ").\n";
}

// 2. Display all students
void displayAll() {
    std::cout << "\n=== All Students ===\n";
    auto students = loadAll();

    if (students.empty()) {
        std::cout << "  No records found.\n";
        return;
    }

    printHeader();
    for (const auto& s : students)
        printStudent(s);
    std::cout << "\n  Total records: " << students.size() << "\n";
}

// 3. Search / display a single student by ID
void searchStudent() {
    std::cout << "\n=== Search Student ===\n";
    int id = readInt("  Enter Student ID: ");

    auto students = loadAll();
    for (const auto& s : students) {
        if (s.id == id) {
            printHeader();
            printStudent(s);
            return;
        }
    }
    std::cout << "  [!] No student found with ID " << id << ".\n";
}

// 4. Update an existing student
void updateStudent() {
    std::cout << "\n=== Update Student ===\n";
    int id = readInt("  Enter Student ID to update: ");

    auto students = loadAll();
    for (auto& s : students) {
        if (s.id == id) {
            std::cout << "  Current record:\n";
            printHeader();
            printStudent(s);
            std::cout << "\n  Enter new details (press Enter to keep current value):\n";

            // Helper lambda: keep old value if user just presses Enter
            auto promptOptional = [](const std::string& prompt, const std::string& current) {
                std::cout << prompt << " [" << current << "]: ";
                std::string input;
                std::getline(std::cin, input);
                if (input.empty()) return current;
                // trim
                size_t start = input.find_first_not_of(" \t");
                size_t end   = input.find_last_not_of(" \t");
                return (start != std::string::npos)
                       ? input.substr(start, end - start + 1)
                       : current;
            };

            s.name   = promptOptional("  Name  ", s.name);
            s.course = promptOptional("  Course", s.course);

            // Age – optional numeric
            std::cout << "  Age   [" << s.age << "]: ";
            std::string ageStr;
            std::getline(std::cin, ageStr);
            if (!ageStr.empty()) {
                try {
                    int newAge = std::stoi(ageStr);
                    if (newAge >= 5 && newAge <= 120) s.age = newAge;
                    else std::cout << "  [!] Invalid age; keeping old value.\n";
                } catch (...) {
                    std::cout << "  [!] Invalid input; keeping old age.\n";
                }
            }

            // GPA – optional numeric
            std::cout << "  GPA   [" << std::fixed << std::setprecision(2) << s.gpa << "]: ";
            std::string gpaStr;
            std::getline(std::cin, gpaStr);
            if (!gpaStr.empty()) {
                try {
                    double newGPA = std::stod(gpaStr);
                    if (newGPA >= 0.0 && newGPA <= 4.0) s.gpa = newGPA;
                    else std::cout << "  [!] GPA must be 0.0-4.0; keeping old value.\n";
                } catch (...) {
                    std::cout << "  [!] Invalid input; keeping old GPA.\n";
                }
            }

            if (saveAll(students))
                std::cout << "  [✓] Student ID " << id << " updated successfully.\n";
            return;
        }
    }
    std::cout << "  [!] No student found with ID " << id << ".\n";
}

// 5. Delete a student
void deleteStudent() {
    std::cout << "\n=== Delete Student ===\n";
    int id = readInt("  Enter Student ID to delete: ");

    auto students = loadAll();
    auto it = std::remove_if(students.begin(), students.end(),
                             [id](const Student& s) { return s.id == id; });

    if (it == students.end()) {
        std::cout << "  [!] No student found with ID " << id << ".\n";
        return;
    }

    // Confirm before deleting
    std::cout << "  Record to delete:\n";
    printHeader();
    printStudent(*it);
    std::cout << "\n  Are you sure? (y/n): ";
    char confirm;
    std::cin >> confirm;
    clearInput();

    if (confirm == 'y' || confirm == 'Y') {
        students.erase(it, students.end());
        if (saveAll(students))
            std::cout << "  [✓] Student ID " << id << " deleted successfully.\n";
    } else {
        std::cout << "  Deletion cancelled.\n";
    }
}

// 6. Display students sorted by GPA (descending)
void displayByGPA() {
    std::cout << "\n=== Students Ranked by GPA ===\n";
    auto students = loadAll();

    if (students.empty()) {
        std::cout << "  No records found.\n";
        return;
    }

    std::sort(students.begin(), students.end(),
              [](const Student& a, const Student& b) { return a.gpa > b.gpa; });

    printHeader();
    for (const auto& s : students)
        printStudent(s);
}

// ─────────────────────────────────────────────
//  Main menu
// ─────────────────────────────────────────────

void showMenu() {
    std::cout << "\n"
              << "╔══════════════════════════════════╗\n"
              << "║   Student Management System      ║\n"
              << "╠══════════════════════════════════╣\n"
              << "║  1. Add Student                  ║\n"
              << "║  2. Display All Students         ║\n"
              << "║  3. Search Student by ID         ║\n"
              << "║  4. Update Student               ║\n"
              << "║  5. Delete Student               ║\n"
              << "║  6. Display Students by GPA      ║\n"
              << "║  0. Exit                         ║\n"
              << "╚══════════════════════════════════╝\n"
              << "  Choice: ";
}

int main() {
    std::cout << "Welcome to the Student Management System\n";

    int choice;
    do {
        showMenu();
        if (!(std::cin >> choice)) {
            clearInput();
            choice = -1;
        } else {
            clearInput();
        }

        switch (choice) {
            case 1: addStudent();     break;
            case 2: displayAll();     break;
            case 3: searchStudent();  break;
            case 4: updateStudent();  break;
            case 5: deleteStudent();  break;
            case 6: displayByGPA();   break;
            case 0: std::cout << "\n  Goodbye!\n"; break;
            default: std::cout << "  [!] Invalid option. Please choose 0-6.\n";
        }
    } while (choice != 0);

    return 0;
}
