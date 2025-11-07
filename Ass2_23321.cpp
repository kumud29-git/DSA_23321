/*Roll No- 23321
Problem Statement:  
"Implementing Queues and Stacks Using Linked Lists for Real-World Task Management 
Systems"  
This problem involves designing and implementing queues and stacks using linked lists, focusing 
on their practical applications in real-world scenarios such as:  
• Task Scheduling System (Queue): Managing tasks in a first-in, first-out (FIFO) order, such 
as print job scheduling or process management in an operating system.  
• Undo/Redo Functionality (Stack): Implementing an undo/redo feature in text editors or 
design software using a last-in, first-out (LIFO) approach. */
#include <iostream>
#include <string>
using namespace std;

// Enum for task priority
enum Priority {
    HIGH = 1,    // first priority
    MEDIUM = 2,  // second priority
    LOW = 3      // last priority
};

//Struct Node
struct Node {
    string task;  
    Priority prio; 
    Node* next;   
};

//Class MyQueue
class MyQueue {
    Node* front;   // first task (highest priority / first added)
    Node* rear;    // last task (lowest priority / last added)

public:
//Constructor
    MyQueue(){
        //Initially both front and rear will be NULL, since the list in empty
    front = NULL;
    rear = NULL;
    }                     
    void addTask(string t, Priority p); // enqueue -> add task with priority
    string completedTask();           // dequeue -> remove completed task
    string nextTask();                // peek -> see next task
    void showTasks();                 // display -> show all tasks
};


// add task (priority-based enqueue)
void MyQueue::addTask(string t, Priority p) {
    Node* newNode = new Node;
    newNode->task = t;
    newNode->prio = p;
    newNode->next = NULL;

    // If queue is empty, insert normally
    if (front == NULL) {
        front = rear = newNode;
        cout << "Task added: " << t << " (Priority " << p << ")\n";
        return;
    }

    // If new task has higher priority than front, insert at front
    if (newNode->prio < front->prio) { 
        newNode->next = front;
        front = newNode;
        cout << "Task added: " << t << " (Priority " << p << ")\n";
        return;
    }

    // Traverse and find proper position (insert before first wth lower priority)
    Node* temp = front;
    while (temp->next != NULL && temp->next->prio <= newNode->prio) {
        temp = temp->next;
    }

    newNode->next = temp->next;
    temp->next = newNode;

    // Update rear if inserted at the end
    if (newNode->next == NULL) {
        rear = newNode;
    }

    cout << "Task added: " << t << " (Priority " << p << ")\n";
}

// completed task (dequeue)
string MyQueue::completedTask() {
    if (front == NULL) {
        cout << "No tasks to complete!\n";
        return "";
    }
    Node* temp = front;
    string t = temp->task;
    front = front->next;

    if (front == NULL) {
        rear = NULL;
    }
    delete temp;
    return t;
}

// peek -> see next task
string MyQueue::nextTask() {
    if (front == NULL) {
        cout << "No pending tasks!\n";
        return "";
    }
    return front->task;
}

// show all tasks
void MyQueue::showTasks() {
    if (front == NULL) {
        cout << "Your To-Do List is empty!\n";
        return;
    }
    cout << "Your To-Do List (Next -> Last, with Priority):\n";
    Node* temp = front;
    while (temp != NULL) {
        cout << "- " << temp->task << " (Priority " << temp->prio << ")\n";
        temp = temp->next;
    }
}

// main func
int main() {
    MyQueue todo;
    int choice;
    string task;
    int p;

    do {
        cout << "\n TO-DO LIST MENU :\n";
        cout << "1. Add Task\n";
        cout << "2. Completed Task\n";
        cout << "3. Show Next Task\n";
        cout << "4. Show All Tasks\n";
        cout << "0. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;
        cin.ignore();

        switch (choice) {
            case 1:
                cout << "Enter task: ";
                getline(cin, task);
                cout << "Enter priority (1-HIGH, 2-MEDIUM, 3-LOW): ";
                cin >> p;
                cin.ignore();
                if (p < 1 || p > 3) p = 3; // default LOW if invalid
                todo.addTask(task, static_cast<Priority>(p));
                break;
            case 2:
                task = todo.completedTask();
                if (task != "") {
                    cout << "Completed: " << task << endl;
                }
                break;
            case 3:
                task = todo.nextTask();
                if (task != "") {
                    cout << "Next Task: " << task << endl;
                }
                break;
            case 4:
                todo.showTasks();
                break;
            case 0:
                cout << "All tasks are managed.\n";
                break;
            default:
                cout << "Invalid choice!\n";
        }
    } while (choice != 0);

    return 0;
}

/* Output:

 TO-DO LIST MENU :
1. Add Task
2. Completed Task
3. Show Next Task
4. Show All Tasks
0. Exit
Enter your choice: 1
Enter task: Practice C++
Enter priority (1-HIGH, 2-MEDIUM, 3-LOW): 2
Task added: Practice C++ (Priority 2)

 TO-DO LIST MENU :
1. Add Task
2. Completed Task
3. Show Next Task
4. Show All Tasks
0. Exit
Enter your choice: 1
Enter task: Revise DSA
Enter priority (1-HIGH, 2-MEDIUM, 3-LOW): 1
Task added: Revise DSA (Priority 1)

 TO-DO LIST MENU :
1. Add Task
2. Completed Task
3. Show Next Task
4. Show All Tasks
0. Exit
Enter your choice: 1
Enter task: Leetcode
Enter priority (1-HIGH, 2-MEDIUM, 3-LOW): 1
Task added: Leetcode (Priority 1)

 TO-DO LIST MENU :
1. Add Task
2. Completed Task
3. Show Next Task
4. Show All Tasks
0. Exit
Enter your choice: 3
Next Task: Revise DSA

 TO-DO LIST MENU :
1. Add Task
2. Completed Task
3. Show Next Task
4. Show All Tasks
0. Exit
Enter your choice: 4
Your To-Do List (Next -> Last, with Priority):
- Revise DSA (Priority 1)
- Leetcode (Priority 1)
- Practice C++ (Priority 2)

 TO-DO LIST MENU :
1. Add Task
2. Completed Task
3. Show Next Task
4. Show All Tasks
0. Exit
Enter your choice: 0
All tasks are managed.*/


 

