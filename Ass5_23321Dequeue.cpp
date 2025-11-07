/*Roll no: 23321
Title: Double Ended Queue
Problem statement: Implement a double-ended queue where insertion and deletion can happen from both ends.
Support operations such as enqueue front, enqueue rear, deque front, dequeue rear.
*/
#include <iostream>
#include <string>   // FIX: use <string>
using namespace std;

#define MAX_SIZE 4

struct MyBlock {
    string name;
    int age;
};

class MyDEQ // Double Ended Queue (DEQ)
{
    int f; // f = front
    int r; // r = rear
    int counterFront;
    int counterRear;

public:
    struct MyBlock mb[MAX_SIZE];

    MyDEQ();

    bool isFull();
    bool isDEQEmpty();
    bool isEmptyFront();
    bool isEmptyRear();

    void enqueueFront();
    void dequeueFront();
    void enqueueRear();
    void dequeueRear();

    void display();
};

MyDEQ ::MyDEQ()
{
    f = -1;
    r = MAX_SIZE;
}

bool MyDEQ ::isFull() // if DEQ is full or not
{
    if (f + 1 == r)
        return true;
    else
        return false;
}

bool MyDEQ ::isDEQEmpty()
{
    return (f == -1 && r == MAX_SIZE);
}

bool MyDEQ ::isEmptyFront() // if DEQ is empty or not, checking from front
{
    if (f == -1)
        return true;
    else
        return false;
}

bool MyDEQ ::isEmptyRear() // if DEQ is empty or not, checking from rear
{
    if (r == MAX_SIZE)
        return true;
    else
        return false;
}

void MyDEQ ::enqueueFront() // get data from front side
{
    if (!isFull()) // if not full then get data
    {
        f++;
        cout << "Enter name: ";
        getline(cin >> ws, mb[f].name);   // FIX: robust getline
        cout << "Enter age: ";
        cin >> mb[f].age;
    }
    else // if full say full
        cout << "Queue is full" << endl;
}

void MyDEQ ::dequeueFront() // overwrite for deleting as using array
{
    if (!isEmptyFront())
    {
        for (int i = 0; i < f; i++)
        {
            mb[i] = mb[i + 1];
        }
        f--;

        if (isDEQEmpty())
        {
            f = -1;
            r = MAX_SIZE;
        }
    }
    else
    {
        cout << "Queue is empty from front to delete" << endl;
    }
}

void MyDEQ ::enqueueRear() // get data from rear side
{
    if (!isFull()) // if not full then get data
    {
        r--;
        cout << "Enter name: ";
        getline(cin >> ws, mb[r].name);   // FIX: robust getline
        cout << "Enter age: ";
        cin >> mb[r].age;
    }
    else // if full say full
        cout << "Queue is full" << endl;
}

void MyDEQ ::dequeueRear() // overwrite for deleting as using array
{
    if (!isEmptyRear())
    {
        r++;

        if (isDEQEmpty())
        {
            f = -1;
            r = MAX_SIZE;
        }
    }
    else
    {
        cout << "Queue is empty from back to delete" << endl;
    }
}
void MyDEQ ::display()
{
    // table
    cout << "Index\t\t" << "Name\t\t\t\t" << "age" << endl;

    if (f == -1 && r == MAX_SIZE)
    {
        cout << "List is empty!" << endl;
    }
    else
    {

        // display front queue
        for (int i = 0; i <= f; i++)
        {
            cout << i << "\t\t" << mb[i].name << "\t\t\t\t" << mb[i].age << endl;
        }

        // display rear queue
        for (int i = r; i <= MAX_SIZE - 1; i++)
        {
            cout << i << "\t\t" << mb[i].name << "\t\t\t\t" << mb[i].age << endl;
        }
    }
}

int main()
{

    MyDEQ dq;

    int option;
    char choice;

    do
    {
        cout << endl;

        dq.display();

        cout << endl;

        cout << "Menu" << endl;
        cout << "1. Insert from front" << endl;
        cout << "2. Delete from front" << endl;
        cout << "3. Insert from back" << endl;
        cout << "4. Delete from back" << endl;
        cout << "Enter your option: ";
        cin >> option;
        cout << endl;

        switch (option)
        {
        case 1:
            dq.enqueueFront();   // FIX: was dequeueFront()
            break;

        case 2:
            dq.dequeueFront();
            break;

        case 3:
            dq.enqueueRear();
            break;

        case 4:
            dq.dequeueRear();
            break;

        default:
            cout << "Entered option invalid" << endl;
            break;
        }

        cout << "Do you wish to continue[y/n]: ";
        cin >> choice;
    } while (choice == 'y');
    return 0;
}
