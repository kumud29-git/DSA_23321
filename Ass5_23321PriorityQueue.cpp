// Roll Number: 23321
/* Title: Priority Queue Implementation - News Channel Simulation
Problem statement:
 A program that manages news headlines with different priority levels.
 Headlines are enqueued and dequeued based on priority (Breaking > International > National > Local).
 Supports insertion, deletion, and display operations using insertion sort for ordering.*/

#include <iostream>
#include <string>
using namespace std;

#define MAX 18

enum NewsPriority
{
    BreakingNews = 1,
    InternationalNews = 2,
    NationalNews = 3,
    LocalNews = 4
};

struct News
{
    string newsName = "";
    NewsPriority priority;
};

class PriorityQueue
{
    struct News headlines[MAX];
    int rear;
    int front;
    int headlinesCount;

public:
    PriorityQueue();
    // bool isFull();

    void getNews();
    void getNewsPriority();
    void displayPriority();
    void setNewsPriority();
    void displayNews();

    // void addNews();
    void removeNews();
};

// Function definition
PriorityQueue::PriorityQueue()
{
    front = rear = -1; // front = -1 && rear = -1
    headlinesCount = 0;
}

void PriorityQueue ::getNews()
{

    if (rear == MAX - 1)
    {
        cout << "Queue is full. Cannot add more news." << endl;
        return;
    }

    if (front == -1 && rear == -1)
    {
        front = rear = 0;
    }
    else
    {
        rear++;
    }

    cout << "Enter news headline: ";
    cin.ignore();
    getline(cin, headlines[rear].newsName);

    getNewsPriority();

    headlinesCount++;

    cout << endl;
}

void PriorityQueue ::displayPriority()
{
    cout << "Set news priority" << endl;
    cout << "1. Breaking News" << endl;
    cout << "2. Internation News" << endl;
    cout << "3. National News" << endl;
    cout << "4. Local News" << endl;
    cout << "Priority: ";
}

void PriorityQueue ::getNewsPriority()
{
    int priority;
    displayPriority();
    cin >> priority;

    if (priority < 1 || priority > 4)
    {
        cout << "Invalid input. Setting priority to Local." << endl;
        priority = 4; // assigned to low
    }

    headlines[rear].priority = NewsPriority(priority);
}

void PriorityQueue::setNewsPriority()
{
    // insertion sort using enum so that 1>2>3>4 for news
    for (int i = front + 1; i <= rear; i++)
    {
        NewsDetails current = headlines[i];
        int j = i - 1;

        while (j >= front && headlines[j].priority > current.priority)
        {
            headlines[j + 1] = headlines[j];
            j--;
        }
        headlines[j + 1] = current;
    }
}

void MyPriorityQueue::removeNews()
{
    if (front == -1)
    {
        cout << "Queue is empty. No news to remove." << endl;
        return;
    }

    // Find the index of news with highest priority (lowest enum value)
    int highestPriorityIndex = front;
    for (int i = front + 1; i <= rear; i++)
    {
        if (headlines[i].priority < headlines[highestPriorityIndex].priority)
        {
            highestPriorityIndex = i;
        }
    }

    cout << "Removing news: " << headlines[highestPriorityIndex].newsName << endl;

    // Shift elements left to remove selected news
    for (int i = highestPriorityIndex; i < rear; i++)
    {
        headlines[i] = headlines[i + 1];
    }

    rear--;

    if (rear < front)
    {
        front = rear = -1;
    }

    headlinesCount--;
}

void PriorityQueue::displayNews()
{
    setNewsPriority();

    if (front == -1)
    {
        cout << "\nNo news to display" << endl;
        return;
    }

    cout << "\n--- News List---" << endl;
    for (int i = front; i <= rear; i++)
    {
        string priorityLabel;
        switch (headlines[i].priority)
        {
        case BreakingNews:
            priorityLabel = "Breaking News";
            break;
        case InternationalNews:
            priorityLabel = "International";
            break;
        case NationalNews:
            priorityLabel = "National";
            break;
        case LocalNews:
            priorityLabel = "Local";
            break;
        }

        cout << i - front + 1 << ". [" << priorityLabel << "] " << headlines[i].newsName << endl;
    }
    cout << endl;
}
int main()
{
    PriorityQueue pq;

    char cont;

    do
    {
        cout << "Menu: " << endl;
        cout << "1. Add News" << endl;
        cout << "2. Remove News" << endl;
        cout << "3. Display News" << endl;

        int option;
        cin >> option;

        switch (option)
        {
        case 1:
            pq.getNews();
            break;

        case 2:
            pq.removeNews();
            break;

        case 3:
            pq.displayNews();
            break;

        default:
            break;
        }
        cout << "Do you wanna continue[y/n]:";
        cin >> cont;
    } while (cont == 'y' || cont == 'Y');

    return 0;
}
/*Output-->
Menu: 
1. Add News
2. Remove News
3. Display News
1
Enter news headline: Cyclone expected!
Set news priority
1. Breaking News
2. Internation News
3. National News
4. Local News
Priority: 1

Do you wanna continue[y/n]:y
Menu: 
1. Add News
2. Remove News
3. Display News
1
Enter news headline: India shaking hands with Russia 
Set news priority
1. Breaking News
2. Internation News
3. National News
4. Local News
Priority: 2

Do you wanna continue[y/n]:y
Menu: 
1. Add News
2. Remove News
3. Display News
3

--- News List---
1. [Breaking News] Cyclone expected!
2. [International] India shaking hands with Russia 

Do you wanna continue[y/n]:y
Menu: 
1. Add News
2. Remove News
3. Display News
2
Removing news: Cyclone expected!
Do you wanna continue[y/n]:y
Menu: 
1. Add News
2. Remove News
3. Display News
3

--- News List---
1. [International] India shaking hands with Russia

Do you wanna continue[y/n]:  */