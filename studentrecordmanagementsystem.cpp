#include <iostream>
#include <string>
#include <stack>
using namespace std;

struct Student {
    string id;
    string name;
    int marks;
    string course;
};

class StudentManager {
private:
    Student* students;
    int capacity;
    int count;

    // Store both index + student for undo
    stack<pair<int, Student>> deletedStack;

public:
    StudentManager(int size) {
        capacity = size;
        count = 0;
        students = new Student[capacity];
    }

    ~StudentManager() {
        delete[] students;
    }

    bool addStudent(string id, string name, int marks, string course) {
        if (count >= capacity) {
            return false;
        }
        students[count] = {id, name, marks, course};
        count++;
        return true;
    }

    bool deleteStudent(string targetId) {
        for (int i = 0; i < count; i++) {
            if (students[i].id == targetId) {
                // Save deleted student
                deletedStack.push({i, students[i]});

                // Shift left
                for (int j = i; j < count - 1; j++) {
                    students[j] = students[j + 1];
                }
                count--;
                return true;
            }
        }
        return false;
    }

    void undoDelete() {
        if (deletedStack.empty()) {
            cout << "Nothing to undo!\n";
            return;
        }

        if (count >= capacity) {
            cout << "Cannot undo. Storage full!\n";
            return;
        }

        auto last = deletedStack.top();
        deletedStack.pop();

        int index = last.first;
        Student s = last.second;

        // Shift right
        for (int i = count; i > index; i--) {
            students[i] = students[i - 1];
        }

        students[index] = s;
        count++;
    }

    int searchStudent(string targetId) {
        for (int i = 0; i < count; i++) {
            if (students[i].id == targetId) {
                return i;
            }
        }
        return -1;
    }

    Student getStudent(int index) {
        return students[index];
    }

    void displayAll() {
        if (count == 0) {
            cout << "No students found!\n";
            return;
        }

        for (int i = 0; i < count; i++) {
            cout << "ID: " << students[i].id
                 << ", Name: " << students[i].name
                 << ", Marks: " << students[i].marks
                 << ", Course: " << students[i].course << endl;
        }
    }

    void bubbleSortByMarks() {
        for (int i = 0; i < count - 1; i++) {
            bool swapped = false;

            for (int j = 0; j < count - i - 1; j++) {
                if (students[j].marks < students[j + 1].marks) {
                    swap(students[j], students[j + 1]);
                    swapped = true;
                }
            }

            if (!swapped) break;
        }
    }
};

int main() {
    StudentManager manager(100);

    int choice;
    string id, name, course;
    int marks;

    while (true) {
        cout << "\n1. Add Student\n2. Delete Student\n3. Undo Delete\n";
        cout << "4. Search Student\n5. Display All\n6. Sort by Marks\n7. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;
        cin.ignore();

        if (choice == 1) {
            cout << "Enter ID: ";
            getline(cin, id);

            cout << "Enter Name: ";
            getline(cin, name);

            cout << "Enter Marks: ";
            cin >> marks;
            cin.ignore();

            cout << "Enter Course: ";
            getline(cin, course);

            if (manager.addStudent(id, name, marks, course)) {
                cout << "Student added successfully!\n";
            } else {
                cout << "Storage full!\n";
            }
        }
        else if (choice == 2) {
            cout << "Enter ID to delete: ";
            getline(cin, id);

            if (manager.deleteStudent(id)) {
                cout << "Student deleted!\n";
            } else {
                cout << "Student not found!\n";
            }
        }
        else if (choice == 3) {
            manager.undoDelete();
        }
        else if (choice == 4) {
            cout << "Enter ID to search: ";
            getline(cin, id);

            int pos = manager.searchStudent(id);

            if (pos != -1) {
                Student s = manager.getStudent(pos);
                cout << "Found: " << s.name
                     << " - " << s.marks << " marks\n";
            } else {
                cout << "Student not found!\n";
            }
        }
        else if (choice == 5) {
            cout << "\nAll Students:\n";
            manager.displayAll();
        }
        else if (choice == 6) {
            manager.bubbleSortByMarks();
            cout << "Sorted by marks (descending)!\n";
        }
        else if (choice == 7) {
            cout << "Exiting...\n";
            break;
        }
        else {
            cout << "Invalid choice!\n";
        }
    }

    return 0;
}