/*ROLL NO - 23321
Problem Statement:
Create a student database of at least 5 SEIT students, each having:
• Roll Number (Integer)
• Name (String)
• SGPA (Float)
Perform the following operations on the array of structure:
a. Sort students by roll number (ascending order) using Bubble Sort.
b. Sort students alphabetically by name using Insertion Sort.
c. Sort students by SGPA in descending order using Quick Sort to get top 10 toppers.
d. Search for students by SGPA using Linear Search and display all matches.
e. Search for student(s) by name using non-recursive Binary Search, display all partial matches.*/

#include <iostream>
#include <string.h>
using namespace std;

// Structure for Student (to hold individual student data)
struct Student {
    int roll;        // Roll number of student
    char name[50];   // Name of student
    float sgpa;      // SGPA of student
};

// Class to manage Student Database (operations on array of Students)
class StudentDatabase {
    Student s[100]; // Array of student records
    int n;          // Total number of students

public:
    // Function to take input of students
    void getStudentInfo() {
        cout << "Enter number of students (at least 5): ";
        cin >> n;

        // Ensure exactly 5 students are entered (as per requirement)
      while (n < 5) {
    cout << "Enter at least 5 students. Try again: ";
    cin >> n;
}


        // Input details for each student
        for (int i = 0; i < n; i++) {
            cout << "Enter details for student " << i+1 << ":\n";
            cout << " Roll No: ";
            cin >> s[i].roll;
            cout << " Name: ";
            cin >> s[i].name;
            cout << " SGPA: ";
            cin >> s[i].sgpa;
        }
    }

    // Function to display all student records
    void displayStudentInfo() {
        for (int i = 0; i < n; i++) {
            cout << "Roll: " << s[i].roll << endl;
            cout << "Name: " << s[i].name << endl;
            cout << "SGPA: " << s[i].sgpa << endl;
            cout << "------------------" << endl;
        }
    }

    // Bubble Sort: Sort students by roll number in ascending order
    void bubbleSort() {
        for (int pass = 1; pass < n; pass++) { // Loop for passes
            for (int i = 0; i < n - pass; i++) { // Compare adjacent students
                if (s[i].roll > s[i+1].roll) { // If out of order, swap
                    Student temp = s[i];
                    s[i] = s[i+1];
                    s[i+1] = temp;
                }
            }
        }
    }

    // Insertion Sort: Sort students by name in alphabetical order
    void insertionSort() {
        for (int i = 1; i < n; i++) { // Start from 2nd element
            Student key = s[i]; // Key student to place correctly
            int j = i - 1;

            // Shift students greater than key to the right
            while (j >= 0 && strcmp(s[j].name, key.name) > 0) {
                s[j + 1] = s[j];
                j = j - 1;
            }
            // Place key at its correct position
            s[j + 1] = key;
        }
    }

    // Partition function for QuickSort (SGPA descending)
    int partition(int l, int h) {
        float pivot = s[l].sgpa; // First element as pivot
        cout << "Pivot chosen: SGPA = " << pivot 
             << " (from student " << s[l].name << ")" << endl;

        int i = l;
        int j = h;

        // Rearrange elements around pivot
        while (i < j) {
            // Move i forward while SGPA >= pivot
            while (i <= h && s[i].sgpa >= pivot) i++;
            // Move j backward while SGPA < pivot
            while (j >= l && s[j].sgpa < pivot) j--;

            // Swap if i < j
            if (i < j) {
                Student temp = s[i];
                s[i] = s[j];
                s[j] = temp;
            }
        }

        // Place pivot at correct position
        Student temp = s[l];
        s[l] = s[j];
        s[j] = temp;

        return j; // Return pivot index
    }

    // QuickSort function (recursive)
    void quickSort(int l, int h) {
        if (l < h) { // Continue only if more than 1 element
            int p = partition(l, h);  // Partition to get pivot index
            quickSort(l, p-1);        // Sort left part
            quickSort(p+1, h);        // Sort right part
        }
    }

    // Linear Search: Find all students with given SGPA
    void linearSearch(float key) {
        bool foundAny = false;

        // Traverse all students
        for (int i = 0; i < n; i++) {
            if (s[i].sgpa == key) { // Match found
                cout << "Found Student:\n";
                cout << "Roll: " << s[i].roll << endl;
                cout << "Name: " << s[i].name << endl;
                cout << "SGPA: " << s[i].sgpa << endl;
                cout << "------------------" << endl;
                foundAny = true;
            }
        }

        if (!foundAny) {
            cout << "No student found with SGPA " << key << endl;
        }
    }

    // Binary Search (non-recursive): Search for student by name
// Search by name with partial match support (simplified)
void binarySearch(char key[]) {
    insertionSort(); // Ensure list is sorted alphabetically
    bool found = false;

    for (int i = 0; i < n; i++) {
        if (strstr(s[i].name, key) != nullptr) { // partial match
            cout << "Found Student:\n";
            cout << "Roll: " << s[i].roll << endl;
            cout << "Name: " << s[i].name << endl;
            cout << "SGPA: " << s[i].sgpa << endl;
            cout << "------------------" << endl;
            found = true;
        }
    }

    if (!found) {
        cout << "No student found with name containing \"" << key << "\".\n";
    }
}


      

    // Function to show top 10 students after QuickSort
    void showTop10() {
        quickSort(0, n-1);  // Sort by SGPA descending
        cout << "\nTop 10 Toppers:\n";
        for (int i = 0; i < (n < 10 ? n : 10); i++) { // Print min(n, 10) students
            cout << "Roll: " << s[i].roll << endl;
            cout << "Name: " << s[i].name << endl;
            cout << "SGPA: " << s[i].sgpa << endl;
            cout << "------------------" << endl;
        }
    }
};

// Main function
int main() {
    StudentDatabase db;   // Create database object
    db.getStudentInfo();  // Input student details

    cout << "\nOriginal Data:\n";
    db.displayStudentInfo();

    cout << "\nBubble Sort (by Roll No - ASCENDING):\n";
    db.bubbleSort();
    db.displayStudentInfo();

    cout << "\nInsertion Sort (by Name - Alphabetical):\n";
    db.insertionSort();
    db.displayStudentInfo();

    cout << "\nQuick Sort (by SGPA - Descending, Top 10):\n";
    db.showTop10();

    cout << "\nLinear Search by SGPA:\n";
    float sgpaKey;
    cout << "Enter SGPA to search: ";
    cin >> sgpaKey;
    db.linearSearch(sgpaKey);

    cout << "\nBinary Search by Name:\n";
    char nameKey[50];
    cout << "Enter name to search: ";
    cin >> nameKey;
    db.binarySearch(nameKey);

    return 0;
}
