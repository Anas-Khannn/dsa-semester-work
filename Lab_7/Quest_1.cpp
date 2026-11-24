#include <iostream>
using namespace std;

class Node
{
public:
    int data;     // patient ticket number
    int priority; // smaller number = more urgent
    Node *next;

    Node(int value, int p)
    {
        data = value;
        priority = p;
        next = nullptr;
    }
};

class PriorityQueue
{
    Node *head;

public:
    PriorityQueue() { head = nullptr; }

    bool isEmpty() const { return head == nullptr; }

    // Insert in ascending priority order.
    // Using <= keeps equal priorities in arrival order (FIFO among ties).
    void enqueue(int value, int priority)
    {
        Node *newNode = new Node(value, priority);

        if (head == nullptr || priority < head->priority)
        {
            newNode->next = head;
            head = newNode;
            return;
        }

        Node *current = head;
        while (current->next != nullptr &&
               current->next->priority <= priority)
        {
            current = current->next;
        }
        newNode->next = current->next;
        current->next = newNode;
    }

    // Remove the head (highest priority) node.
    bool dequeue(int &value, int &p)
    {
        if (isEmpty())
            return false;
        Node *temp = head;
        value = temp->data;
        p = temp->priority;
        head = head->next;
        delete temp;
        return true;
    }

    bool front(int &value, int &p) const
    {
        if (isEmpty())
            return false;
        value = head->data;
        p = head->priority;
        return true;
    }

    void display() const
    {
        Node *current = head;
        while (current != nullptr)
        {
            cout << "Ticket: " << current->data
                 << " | Priority: " << current->priority << endl;
            current = current->next;
        }
    }

    ~PriorityQueue()
    {
        while (head != nullptr)
        {
            Node *temp = head;
            head = head->next;
            delete temp;
        }
    }
};

int main()
{
    PriorityQueue pq;

    // Given test data
    pq.enqueue(501, 3);
    pq.enqueue(502, 1);
    pq.enqueue(503, 2);
    pq.enqueue(504, 1);
    pq.enqueue(505, 4);

    cout << "Linked list after all insertions:" << endl;
    pq.display();

    int ticket, p;
    pq.front(ticket, p);
    cout << "\nNext patient to serve (front): Ticket " << ticket
         << " (priority " << p << ")" << endl;

    cout << "\nService order:" << endl;
    while (pq.dequeue(ticket, p))
        cout << "Ticket " << ticket << " (priority " << p << ")" << endl;

    if (!pq.dequeue(ticket, p))
        cout << "\nQueue is empty - no more patients." << endl;

    return 0;
}
