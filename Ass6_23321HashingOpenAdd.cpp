// Roll number: 23321
/*
Problem Statement:
Develop a hashing-based system for securely storing user credentials,
where usernames act as keys and hashed passwords as values.
Implement and demonstrate collision handling using:
• Chaining (Array-based collision resolution)
• Open Addressing (Linear or Quadratic Probing without chaining)
*/

#include <iostream>
#include <string>
using namespace std;

#define MAX_SIZE 10

struct StudentDetails
{
    int roll_num;
    string name;
    int div;
    char batch;
    string dept;
};

class StudentList
{
    StudentDetails studentList[MAX_SIZE];

public:
    StudentList();

    void initAllIndex(StudentDetails studentList[]);
    StudentDetails getStudentDetails();
    int hashFunction(int num);
    void putStudentDetails(StudentDetails studentList[], StudentDetails sd);
    bool isFull(StudentDetails studentList[]);
    void displayResult(StudentDetails studentList[], int roll_num);
    void displayList(StudentDetails studentList[]);
};

StudentList::StudentList()
{
    initAllIndex(studentList);
}

void StudentList::initAllIndex(StudentDetails studentList[])
{
    for (int i = 0; i < MAX_SIZE; i++)
    {
        studentList[i].roll_num = -1;
    }
}

StudentDetails StudentList::getStudentDetails()
{
    StudentDetails sd;

    cout << "Enter student details" << endl;
    cout << "Roll number: ";
    cin >> sd.roll_num;
    cout << "Name: ";
    cin.ignore();
    getline(cin, sd.name);
    cout << "Division: ";
    cin >> sd.div;
    cout << "Batch: ";
    cin >> sd.batch;
    cout << "Department: ";
    cin.ignore();
    getline(cin, sd.dept);

    return sd;
}

int StudentList::hashFunction(int num)
{
    return num % MAX_SIZE;
}

void StudentList::putStudentDetails(StudentDetails studentList[], StudentDetails sd)
{
    if (isFull(studentList))
    {
        cout << "List is full. Data wasn't added." << endl;
        return;
    }

    int hashKey = hashFunction(sd.roll_num);

    if (studentList[hashKey].roll_num == -1)
    {
        studentList[hashKey] = sd;
        cout << "Data added successfully at index " << hashKey << endl;
    }
    else
    {
        cout << "Collision detected at index " << hashKey << ". Using linear probing..." << endl;
        int temp = (hashKey + 1) % MAX_SIZE;
        while (temp != hashKey)
        {
            if (studentList[temp].roll_num == -1)
            {
                studentList[temp] = sd;
                cout << "Data added successfully at index " << temp << endl;
                return;
            }
            temp = (temp + 1) % MAX_SIZE;
        }
        cout << "No empty slot found. Data not added." << endl;
    }
}

bool StudentList::isFull(StudentDetails studentList[])
{
    for (int i = 0; i < MAX_SIZE; i++)
        if (studentList[i].roll_num == -1)
            return false;
    return true;
}

void StudentList::displayResult(StudentDetails studentList[], int roll_num)
{
    int hashKey = hashFunction(roll_num);
    int i = hashKey;

    do
    {
        if (studentList[i].roll_num == roll_num)
        {
            cout << "\n--- Student Found ---\n";
            cout << "Roll No: " << studentList[i].roll_num << endl;
            cout << "Name: " << studentList[i].name << endl;
            cout << "Division: " << studentList[i].div << endl;
            cout << "Batch: " << studentList[i].batch << endl;
            cout << "Department: " << studentList[i].dept << endl;
            return;
        }
        i = (i + 1) % MAX_SIZE;
    } while (i != hashKey);

    cout << "No data available for Roll No " << roll_num << endl;
}

void StudentList::displayList(StudentDetails studentList[])
{
    cout << "\nIndex\tRoll No\tDivison\tBatch\tDepartment\tName" << endl;
    for (int i = 0; i < MAX_SIZE; i++)
    {
        cout << i << "\t";
        if (studentList[i].roll_num == -1)
            cout << "Empty\n";
        else
            cout << studentList[i].roll_num << "\t" << studentList[i].div << "\t" << studentList[i].batch << "\t" << studentList[i].dept << "\t\t" << studentList[i].name << endl;
    }
}

int main()
{
    StudentList sl;
    StudentDetails studentList[MAX_SIZE]; // ADDED: external table to use with the API
    sl.initAllIndex(studentList);         // ADDED: initialize external table

    int choice;
    char con;

    do
    {
        cout << "\nMENU" << endl;
        cout << "1. Add a student detail" << endl;
        cout << "2. Display student list" << endl;
        cout << "3. Search with roll number" << endl;
        cout << "4. Exit" << endl;
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
        {
            StudentDetails sd = sl.getStudentDetails(); // FIX: s1 -> sl
            sl.putStudentDetails(studentList, sd);      // FIX: s1 -> sl
            break;
        }
        case 2:
            sl.displayList(studentList); // FIX: s1 -> sl
            break;
        case 3:
        {
            int roll;
            cout << "Enter roll number to search: ";
            cin >> roll;
            sl.displayResult(studentList, roll); // FIX: s1 -> sl
            break;
        }
        case 4:
            cout << "Exiting..." << endl;
            return 0;
        default:
            cout << "Invalid input! Try again." << endl;
            break;
        }

        cout << "\nDo you want to continue [y/n]: ";
        cin >> con;
    } while (con == 'y' || con == 'Y');

    return 0;
}
