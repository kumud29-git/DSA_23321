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

//Class contact
class contact {
public:
    string name;
    string phone;
    string email;
    contact* prev;
    contact* next;
};

//Bool Validation fucntions

//Name Validation
bool isValidName(const string& name) {
    //this for() checks every character in the string
    for (char ch : name) {
        //if checks if every character in the string lies between A and Z or a and z
        if (((ch >= 'A' && ch <= 'Z') ||
              (ch >= 'a' && ch <= 'z')))
            return true;
    }
    return false;
}

//Phone Validation
bool isValidPhone(const string& phone) {
    if (phone.length() != 10) return false;
    for (char ch : phone) {
        if ((ch >= '0' && ch <= '9')) return true;
    }
    return false;
}

//Class contactlist
class contactlist {
private:
    contact* head;

public:
    // Constructor 
    contactlist() {
        head = NULL;
    }

    // Destructor
    ~contactlist() {
        if (head != NULL) {
            contact* current = head->next;
            while (current != NULL) {
                contact* temp = current;
                current = current->next;
                delete temp;
            }
            head->next = NULL;
        }
        cout << "All contacts except head deleted.\n";
    }

    //Function declaration
    contact* getNode();
    void insertAtBeginning();
    void insertAtEnd();
    void insertAfterPhone();
    void display();
    void searchByPhone(string phone);
    void deleteByPhone(string phone);
    void reverseList();
};

// Getnode is used to create the node
contact* contactlist::getNode() {
    string name, email, phone, address;

    do {
        cout << "Enter name (alphabets only): ";
        cin >> name;
    } while (isValidName(name)==false);//while loop runs as long as the name is invalid

    do {
        cout << "Enter phone (10 digits): ";
        cin >> phone;
    } while (isValidPhone(phone)==false);//while loop runs as long as the name is invalid


    
        cout << "Enter email: ";
        cin >> email;
   


    contact* temp = new contact;
    temp->name = name;
    temp->phone = phone;
    temp->email = email;
    temp->prev = NULL;
    temp->next = NULL;

    return temp;
}

// Insert at beginning inserts the node at the beginning of the list
void contactlist::insertAtBeginning() {
    contact* t = getNode();
    //if the head is NULL, the new node is equal to head
    if (head == NULL) {
        head = t;
    } else {
        //else the node is inserted in the beginning
        t->next = head;
        head->prev = t;
        head = t;
    }
    cout << "Contact inserted at beginning.\n";
}

// Insert at end inserts the node/contact at the end of the list
void contactlist::insertAtEnd() {
    contact* t = getNode();
    //if the head is NULL then the new node is equal to head
    if (head == NULL) {
        head = t;
    } else {
        
        //else the node is inserted at the end 
        contact* p = head;
        while (p->next != NULL)
            p = p->next;
        p->next = t;
        t->prev = p;
    }
    cout << "Contact inserted at end.\n";
}

// Insert after address
/*void contactlist::insertAfterPhone() {
    string targetPhone;
    contact* p = head;
    //the loop runs while the head is not NULL and the node is not the target node
    while (p != NULL && p->phone != targetPhone) {
        p = p->next;
    }
    //if the phone is NULL, then the phone no. does not exist
    if (p == NULL) {
        cout << "Target phone not found.\n";
        return;
    }

    contact* t = getNode();
    t->next = p->next;
    t->prev = p;
    
    //if the head's next is not equal to NULL, it'll traverse
    if (p->next != NULL) {
        p->next->prev = t;
    }

    p->next = t;
    cout << "Contact inserted after given address.\n";
}
    */

    void contactlist::insertAfterPhone() {
    string targetPhone;
    cout << "Enter the phone number after which to insert: ";
    cin >> targetPhone;

    contact* p = head;

    while (p != NULL && p->phone != targetPhone) {
        p = p->next;
    }

    if (p == NULL) {
        cout << "Target phone not found.\n";
        return;
    }

    contact* t = getNode(); // assumes getNode() takes user input for new contact
    t->next = p->next;
    t->prev = p;

    if (p->next != NULL) {
        p->next->prev = t;
    }

    p->next = t;
    cout << "Contact inserted after given phone number.\n";
}





// Display displays all the contacts
void contactlist::display() {
    //if head is NULL then the contact list will be empty
    if (head == NULL) {
        cout << "Contact list is empty.\n";
        return;
    }
    contact* p = head;
    //while head is not equal to NULL the following code will run
    while (p != NULL) {
        cout << "\nName: " << p->name
             << "\nPhone: " << p->phone
             << "\nEmail: " << p->email<<endl;
        p = p->next;
    }
}

// Search by phone is used to search contacts using phone no.
void contactlist::searchByPhone(string phone) {
    contact* p = head;
    //while head is not NULL the following code will run
    while (p != NULL) {
        //if the current node is equal to target node
        if (p->phone == phone) {
            cout << "Contact Found:\n";
            cout << "Name: " << p->name << ", Phone: " << p->phone
                 << ", Email: " << p->email << "\n";
            return;
        }
        p = p->next;
    }
    cout << "Contact not found.\n";
}

// Delete by phone deletes the contact using phone
void contactlist::deleteByPhone(string phone) {
    //Here p is the node to be deleted
    contact* p = head;
    //while head is not NULL and the current node is not the target node
    while (p != NULL && p->phone != phone) {
        p = p->next;
    }

    //if the phone is equal to NULL
    if (p == NULL) {
        cout << "Contact not found.\n";
        return;
    }
   
    //if the previous node is not equal to NULL, the following code will run
    if (p->prev != NULL) {
        p->prev->next = p->next;
    } else {
        head = p->next;
    }

    //if the next node is not equal to NULL the following code will run
    if (p->next != NULL) {
        p->next->prev = p->prev;
    }

    delete p;// the ndode will be deleted
    cout << "Contact deleted.\n";
}

// Reverse list is used to reverse the contactlist
void contactlist::reverseList() {
    contact* curr = head;
    contact* temp = NULL;

    //while loop occurs till the current is not equal to NULL
    while (curr != NULL) {
        temp = curr->prev;
        curr->prev = curr->next;
        curr->next = temp;
        curr = curr->prev;
    }

    //if the temp is not equal to NULL the following code will run
    if (temp != NULL) {
        head = temp->prev;
    }

    cout << "List reversed.\n";
}

// Main function
int main() {
    contactlist c;
    int choice;

    while (true) {
        cout << "\n--- Menu ---\n";
        cout << "1. Insert at Beginning\n";
        cout << "2. Insert at End\n";
        cout << "3. Insert After Phone\n";
        cout << "4. Display Contacts\n";
        cout << "5. Delete Contact by Phone\n";
        cout << "6. Search Contact by Phone\n";
        cout << "7. Reverse Contact List\n";
        cout << "8. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        if (choice == 8) {
            cout << "Exiting...\n";
            break;
        }

        switch (choice) {
        case 1:
            c.insertAtBeginning();
            break;
        case 2:
            c.insertAtEnd();
            break;
        case 3: {
            string phone;
            c.insertAfterPhone();
            break;
        }
        case 4:
            c.display();
            break;
        case 5: {
             string  phone;
            cout << "Enter phone number to delete: ";
            cin >> phone;
            c.deleteByPhone(phone);
            break;
        }
        case 6: {
            string phone;
            cout << "Enter phone number to search: ";
            cin >> phone;
            c.searchByPhone(phone);
            break;
        }
        case 7:
            c.reverseList();
            break;
        default:
            cout << "Invalid choice.\n";
        }
    }

    return 0;
}