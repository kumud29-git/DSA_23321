/*Name: Kumud R. Kojabe
 Div: SY-11
 Roll no: 23321
 ASSIGNMENT 1
 ----------------------------------------------------------------------------------
 Problem Statement:
"Efficient Data Management Using Linked Lists: Implementing Dynamic Operations for
Contact Management System"
Utilize Singly and Doubly Linked Lists to manage a Contact Management System. The system
will support key operations such as:
• Creating a contact list dynamically.
• Adding new contacts efficiently.
• Deleting contacts when no longer needed.
• Searching for specific contacts based on name or number.
• Reversing the contact list for alternate viewing orders.
• Traversing through the list to display all stored contacts.
------------------------------------------------------------------------------------
*/

#include <iostream>
#include <string>
using namespace std;

struct Contact
{
    string name;
    string phone;
    string email;
    Contact *next;
};

// Bool Validation Functions
bool isValidName(const string &name)
{
    // This for loop will check every character in the string
    for (char ch : name)
    {
        // This if condition checks if the characters in the string lies between A and Z or a and z
        if (((ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z')))
            return true;
    }
    return false;
}

bool isValidPhone(const string &phone)
{
    if (phone.length() != 10)
        return false; // This function is used to check the length of the string
    // This for loop checks through every character in the string
    for (char ch : phone)
    {
        if ((ch >= '0' && ch <= '9'))
            return true; // This if condiiton states that the the characters should be between 0 to 9
    }
    return false;
}

// Class
class Contactlist
{
    Contact *head;

public:
    // Constructor
    Contactlist()
    {
        head = NULL;
    }

    // Destructor
    ~Contactlist()
    {
        Contact *current = head;
        if (current != NULL)
        {
            Contact *nextNode = current->next;
            while (nextNode != NULL)
            {
                Contact *temp = nextNode;
                nextNode = nextNode->next;
                delete temp;
            }
            head->next = NULL; // head stays but no linked nodes
        }
    }
    // Decalration of all the functions
    void newContact(string &name, string &phone, string &email);

    void insertAtB(const string &name, const string &phone, const string &email);
    void insertAtE(const string &name, const string &phone, const string &email);
    void insertAfterValue();

    void display();
    void searchByPhone(const string &phone);
    void deleteContact(const string &phone);
    void reverse();
};

//  Function Definitions
void Contactlist::newContact(string &name, string &phone, string &email)
{
    // Name
    do
    {
        cout << "Enter name (alphabets only): ";
        cin >> name;
    } while (isValidName(name) == false); // This do while loop states that the the questions will be repeatedly asked in a loop until the name is valid

    // Phone

    do
    {
        cout << "Enter phone (10 digits): ";
        cin >> phone;
    } while (isValidPhone(phone) == false); // This do while loop states that the the questions will be repeatedly asked in a loop until the phone is valid

    // email
    cout << "Enter email: ";
    cin >> email;
}
// get node is used to create a new node and is called inside functions whenever needed
Contact *getNode(const string &name, const string &phone, const string &email)
{
    Contact *node1 = new Contact;
    node1->name = name;
    node1->phone = phone;
    node1->email = email;
    node1->next = NULL;
    return node1;
}

void Contactlist::insertAtB(const string &name, const string &phone, const string &email)
{
    Contact *temp = getNode(name, phone, email);
    temp->next = head;
    head = temp;
}

void Contactlist::insertAtE(const string &name, const string &phone, const string &email)
{
    Contact *temp = getNode(name, phone, email);
    if (head == NULL)
    {
        head = temp;
    }
    else
    {
        Contact *p = head;
        while (p->next != NULL)
        {
            p = p->next;
        }
        p->next = temp;
    }
}

void Contactlist::insertAfterValue()
{
    string targetPhone, newName, newPhone, newEmail;
    cout << "Enter the phone number after which to insert: ";
    cin >> targetPhone;
    // Getting data for the new contact
    cout << "Enter the name" << endl;
    cin >> newName;
    cout << "Enter the phone" << endl;
    cin >> newPhone;
    cout << "Enter the email" << endl;
    cin >> newEmail;

    Contact *current = head;
    // This while loop states that the it will run if the head is not NULL and the current node is not target node
    while (current != NULL && current->phone != targetPhone)
    {
        current = current->next;
    }

    // If the head is not NULL and we've finally reached the tarhet node following code will run
    if (current != NULL)
    {
        getNode(newName, newPhone, newEmail);
        Contact *temp = getNode(newName, newPhone, newEmail);
        temp->next = current->next;
        current->next = temp;
        cout << "Contact inserted after " << targetPhone << endl;
    }
    else
    {
        // This will show up if the required phone number does not exist in the linkedlist/contactlist
        cout << "Phone number not found!" << endl;
    }
}

void Contactlist::display()
{
    Contact *p = head;
    // if head is NULL, the list is empty since head is the initiation of the list
    if (p == NULL)
    {
        cout << "Contact list is empty." << endl;
        return;
    }
    cout << "Contact List:\n";
    // while loop runs as long as the head is not NULL, in other words list not empty
    while (p != NULL)
    {
        cout << "Name: " << p->name
             << ", Phone: " << p->phone
             << ", Email: " << p->email;
        p = p->next;
    }
}
// Search by phone will search the required contact using the phone
void Contactlist::searchByPhone(const string &phone)
{
    Contact *p = head;
    // This while loop will work as long as the head is not NULL
    while (p != NULL)
    {
        if (p->phone == phone)
        {
            cout << "Contact Found:\n";
            cout << "Name: " << p->name << ", Phone: " << p->phone << ", Email: " << p->email << endl;
            return;
        }
        p = p->next;
    }
    // If the above condition is not satisfied, then the phone number does not exist
    cout << "Contact with phone number " << phone << " not found." << endl;
}
// Delete contact is used to delete contacts from the contactlist
// In this case I've used delete contact using phone number
void Contactlist::deleteContact(const string &phone)
{
    // If head is NULL then list is empty
    if (head == NULL)
    {
        cout << "List is empty." << endl;
        return; // This return statement immediately stops the loop once the condition is satisfied
    }
    // Here p is the node to be deleted
    Contact *p = head;
    Contact *prev = NULL;

    // This while loop states to run this loop as long as the head is not NULL and the current node is not the target node
    while (p != NULL && p->phone != phone)
    {
        prev = p;
        p = p->next;
    }
    // if head is NULL, then contact not found since the contact does not exist or has already been deleted
    if (p == NULL)
    {
        cout << "Contact not found." << endl;
        return;
    }
    // if the contact is head then following code runs
    if (p == head)
    {
        head = head->next; // If p is head then point head towards the next node
    }
    else
    {
        prev->next = p->next; // If the contact is not head then it'll traverse
    }

    delete p; // this deletes the contact
    cout << "Contact deleted." << endl;
}

// Reverse fucntion is used to reverse the contactlist
void Contactlist::reverse()
{
    Contact *current = head;
    Contact *prev = NULL;
    Contact *next = NULL;

    // while loop runs as long as the head is not NULL
    while (current != NULL)
    {
        next = current->next;
        current->next = prev;
        prev = current;
        current = next;
    }
    head = prev;
    cout << "List reversed." << endl;
}

int main()
{
    Contactlist c;
    int choice;
    string name, phone, email;

    do
    {
        cout << "--- MENU ---" << endl;
        cout << "1. Insert at Beginning" << endl;
        cout << "2. Insert at End" << endl;
        cout << "3. Insert after Phone Number" << endl;
        cout << "4. Display Contact List" << endl;
        cout << "5. Search by Phone Number" << endl;
        cout << "6. Delete by Phone Number" << endl;
        cout << "7. Reverse Contact List" << endl;
        cout << "8. Exit" << endl;
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            c.newContact(name, phone, email);
            c.insertAtB(name, phone, email);
            break;
        case 2:
            c.newContact(name, phone, email);
            c.insertAtE(name, phone, email);
            break;
        case 3:
            c.insertAfterValue();
            break;
        case 4:
            c.display();
            break;
        case 5:
            cout << "Enter phone to search: ";
            cin >> phone;
            c.searchByPhone(phone);
            break;
        case 6:
            cout << "Enter phone to delete: ";
            cin >> phone;
            c.deleteContact(phone);
            break;
        case 7:
            c.reverse();
            c.display();
            break;
        case 8:
            cout << "Exiting program..." << endl;
            break;

        default:
            cout << "Invalid choice!" << endl;
        }
    } while (choice != 8);

    return 0;
}

/*
PS C:\Users\Dell\OneDrive\Desktop\DSA> g++ A1SLL.cpp
PS C:\Users\Dell\OneDrive\Desktop\DSA> ./a.exe
--- MENU ---
1. Insert at Beginning
2. Insert at End
3. Insert after Phone Number
4. Display Contact List
5. Search by Phone Number
6. Delete by Phone Number
7. Reverse Contact List
8. Exit
Enter your choice: 1
Enter name (alphabets only): Kumud
Enter phone (10 digits): 1234567898
Enter email: kum@gmail.com
--- MENU ---
1. Insert at Beginning
2. Insert at End
3. Insert after Phone Number
4. Display Contact List
5. Search by Phone Number
6. Delete by Phone Number
7. Reverse Contact List
8. Exit
Enter your choice: 2
Enter name (alphabets only): 123
Enter name (alphabets only): Rashi
Enter phone (10 digits): 123
Enter phone (10 digits): 9876543212
Enter email: rash@gmail.com
--- MENU ---
1. Insert at Beginning
2. Insert at End
3. Insert after Phone Number
4. Display Contact List
5. Search by Phone Number
6. Delete by Phone Number
7. Reverse Contact List
8. Exit
Enter your choice: 5
Enter phone to search: 1234567898
Contact Found:
Name: Kumud, Phone: 1234567898, Email: kum@gmail.com
--- MENU ---
1. Insert at Beginning
2. Insert at End
3. Insert after Phone Number
4. Display Contact List
5. Search by Phone Number
6. Delete by Phone Number
7. Reverse Contact List
8. Exit
Enter your choice: 6
Enter phone to delete: 9876543212
Contact deleted.
--- MENU ---
1. Insert at Beginning
2. Insert at End
3. Insert after Phone Number
4. Display Contact List
5. Search by Phone Number
6. Delete by Phone Number
7. Reverse Contact List
8. Exit
Enter your choice: 4
Contact List:
Name: Kumud, Phone: 1234567898, Email: kum@gmail.com--- MENU ---
1. Insert at Beginning
2. Insert at End
3. Insert after Phone Number
4. Display Contact List
5. Search by Phone Number
6. Delete by Phone Number
7. Reverse Contact List
8. Exit
Enter your choice: 3
Enter the phone number after which to insert: 1234567898
Enter the name
Sara
Enter the phone
4321234321
Enter the email
sara@gmail.com
Contact inserted after 1234567898
--- MENU ---
1. Insert at Beginning
2. Insert at End
3. Insert after Phone Number
4. Display Contact List
5. Search by Phone Number
6. Delete by Phone Number
7. Reverse Contact List
8. Exit
Enter your choice: 4
Contact List:
Name: Kumud, Phone: 1234567898, Email: kum@gmail.comName: Sara, Phone: 4321234321, Email: sara@gmail.com--- MENU ---
1. Insert at Beginning
2. Insert at End
3. Insert after Phone Number
4. Display Contact List
5. Search by Phone Number
6. Delete by Phone Number
7. Reverse Contact List
8. Exit
Enter your choice: 7
List reversed.
Contact List:
Name: Sara, Phone: 4321234321, Email: sara@gmail.comName: Kumud, Phone: 1234567898, Email: kum@gmail.com--- MENU ---
1. Insert at Beginning
2. Insert at End
3. Insert after Phone Number
4. Display Contact List
5. Search by Phone Number
6. Delete by Phone Number
7. Reverse Contact List
8. Exit
Enter your choice: 8
Exiting program...*/