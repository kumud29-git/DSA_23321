/*Roll no: 23321
 Title: File Handling
 Problem statement: Department maintains student database. The file contains roll number, name, 
division and address. Implement a CPP program to - 
1. Create a sequential file to store and maintain student data.  
2. It should allow the user to add and delete information of students.  
3. Display information of particular student.  
i. If the student record does not exist an appropriate message is displayed.  
ii. If student record is found it should display the student details.*/
#include <fstream>
#include <string>
using namespace std;

// Structure for student record
struct Student
{
    int rollno;
    string name;
    string division;
    string address;
    string dob;
    float percentage;
    char grade;
};

// Class to handle all file operations
class StudentFile
{
public:
    string filename;

    // Constructor
    StudentFile(string fname = "StudentData.txt")
    {
        filename = fname;
    }

    // Create a file and write multiple records
    void CreateAFile()
    {
        ofstream file(filename);
        if (!file)
        {
            cout << "Error creating file!" << endl;
            return;
        }

        int n;
        cout << "Enter number of students: ";
        cin >> n;

        Student s;
        for (int i = 0; i < n; i++)
        {
            cout << "\nEnter details of student " << i + 1 << endl;
            cout << "Roll No: ";
            cin >> s.rollno;
            cout << "Name: ";
            cin.ignore();
            getline(cin, s.name);
            cout << "Division: ";
            getline(cin, s.division);
            cout << "Address: ";
            getline(cin, s.address);
            cout << "Date of Birth: ";
            getline(cin, s.dob);
            cout << "Percentage: ";
            cin >> s.percentage;
            cout << "Grade: ";
            cin >> s.grade;

            file << s.rollno << " " << s.name << " " << s.division << " " << s.address << " "
                 << s.dob << " " << s.percentage << " " << s.grade << endl;
        }

        file.close();
        cout << "\nFile created successfully.\n";
    }

    // Display all student records
    void DisplayFileContents()
    {
        ifstream file(filename);
        if (!file)
        {
            cout << "File not found!" << endl;
            return;
        }

        Student s;
        cout << "\n--- STUDENT RECORDS ---\n";
        while (file >> s.rollno >> s.name >> s.division >> s.address >> s.dob >> s.percentage >> s.grade)
        {
            cout << "\nRoll No: " << s.rollno
                 << "\nName: " << s.name
                 << "\nDivision: " << s.division
                 << "\nAddress: " << s.address
                 << "\nDOB: " << s.dob
                 << "\nPercentage: " << s.percentage
                 << "\nGrade: " << s.grade << endl;
        }

        file.close();
    }

    // Add a new student record
    void AddNewRecords()
    {
        ofstream file(filename, ios::app);
        if (!file)
        {
            cout << "File not found!" << endl;
            return;
        }

        Student s;
        cout << "\nEnter details of new student:\n";
        cout << "Roll No: ";
        cin >> s.rollno;
        cout << "Name: ";
        cin.ignore();
        getline(cin, s.name);
        cout << "Division: ";
        getline(cin, s.division);
        cout << "Address: ";
        getline(cin, s.address);
        cout << "Date of Birth: ";
        getline(cin, s.dob);
        cout << "Percentage: ";
        cin >> s.percentage;
        cout << "Grade: ";
        cin >> s.grade;

        file << s.rollno << " " << s.name << " " << s.division << " " << s.address << " "
             << s.dob << " " << s.percentage << " " << s.grade << endl;

        file.close();
        cout << "\nRecord added successfully.\n";
    }

    // Search for a record by roll number
    void SearchRecord()
    {
        ifstream file(filename);
        if (!file)
        {
            cout << "File not found!" << endl;
            return;
        }

        int key;
        cout << "Enter roll number to search: ";
        cin >> key;

        Student s;
        bool found = false;
        while (file >> s.rollno >> s.name >> s.division >> s.address >> s.dob >> s.percentage >> s.grade)
        {
            if (s.rollno == key)
            {
                cout << "\nRecord found!\n";
                cout << "Roll No: " << s.rollno
                     << "\nName: " << s.name
                     << "\nDivision: " << s.division
                     << "\nAddress: " << s.address
                     << "\nDOB: " << s.dob
                     << "\nPercentage: " << s.percentage
                     << "\nGrade: " << s.grade << endl;
                found = true;
                break;
            }
        }

        if (!found)
            cout << "\nRecord not found!\n";
        file.close();
    }

    // Modify a record
    void ModifyRecord()
    {
        ifstream file(filename);
        ofstream temp("Temp.txt");

        if (!file || !temp)
        {
            cout << "Error opening file!" << endl;
            return;
        }

        int key;
        cout << "Enter roll number to modify: ";
        cin >> key;

        Student s;
        bool found = false;
        while (file >> s.rollno >> s.name >> s.division >> s.address >> s.dob >> s.percentage >> s.grade)
        {
            if (s.rollno == key)
            {
                cout << "\nEnter new details:\n";
                cout << "Name: ";
                cin.ignore();
                getline(cin, s.name);
                cout << "Division: ";
                getline(cin, s.division);
                cout << "Address: ";
                getline(cin, s.address);
                cout << "Date of Birth: ";
                getline(cin, s.dob);
                cout << "Percentage: ";
                cin >> s.percentage;
                cout << "Grade: ";
                cin >> s.grade;
                found = true;
            }
            temp << s.rollno << " " << s.name << " " << s.division << " " << s.address << " "
                 << s.dob << " " << s.percentage << " " << s.grade << endl;
        }

        file.close();
        temp.close();

        remove(filename.c_str());
        rename("Temp.txt", filename.c_str());

        if (found)
            cout << "\nRecord modified successfully.\n";
        else
            cout << "\nRecord not found!\n";
    }

    // Delete a record
    void DeleteRecord()
    {
        ifstream file(filename);
        ofstream temp("Temp.txt");

        if (!file || !temp)
        {
            cout << "Error opening file!" << endl;
            return;
        }

        int key;
        cout << "Enter roll number to delete: ";
        cin >> key;

        Student s;
        bool found = false;
        while (file >> s.rollno >> s.name >> s.division >> s.address >> s.dob >> s.percentage >> s.grade)
        {
            if (s.rollno == key)
            {
                found = true;
                continue;
            }
            temp << s.rollno << " " << s.name << " " << s.division << " " << s.address << " "
                 << s.dob << " " << s.percentage << " " << s.grade << endl;
        }

        file.close();
        temp.close();

        remove(filename.c_str());
        rename("Temp.txt", filename.c_str());

        if (found)
            cout << "\nRecord deleted successfully.\n";
        else
            cout << "\nRecord not found!\n";
    }
};

// Main function
int main()
{
    StudentFile sf;
    int choice;

    do
    {
        cout << "\n===== STUDENT FILE HANDLING SYSTEM =====\n";
        cout << "1. Create File\n";
        cout << "2. Display File\n";
        cout << "3. Add Record\n";
        cout << "4. Search Record\n";
        cout << "5. Modify Record\n";
        cout << "6. Delete Record\n";
        cout << "0. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            sf.CreateAFile();
            break;
        case 2:
            sf.DisplayFileContents();
            break;
        case 3:
            sf.AddNewRecords();
            break;
        case 4:
            sf.SearchRecord();
            break;
        case 5:
            sf.ModifyRecord();
            break;
        case 6:
            sf.DeleteRecord();
            break;
        case 0:
            cout << "Exiting program...\n";
            break;
        default:
            cout << "Invalid choice! Try again.\n";
        }
    } while (choice != 0);

    return 0;
}
