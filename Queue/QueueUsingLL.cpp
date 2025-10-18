#include <iostream>
using namespace std;

class Node
{
public:
    int data;
    Node *next;

    Node(int data)
    {
        this->data = data;
        next = NULL;
    }
};

class Queue
{
public:
    Node *front;
    Node *rear;

    Queue()
    {
        front = rear = NULL;
    }

    void enqueue(int data)
    {
        Node *newNode = new Node(data);

        if (rear == NULL)
        {
            front = rear = newNode;
            return;
        }

        rear->next = newNode;
        rear = newNode;
    }

    void deque()
    {
        if (isEmpty())
        {
            cout << "Queue is Empty. Cannot dequeue element." << endl;
            return;
        }

        Node *temp = front;
        front = front->next;

        if (front == NULL)
        {
            rear = NULL;
        }

        delete temp;
    }

    void printQueue()
    {
        if (isEmpty())
        {
            cout << "Queue is Empty. Cannot dequeue element." << endl;
            return;
        }

        Node *temp = front;
        while (temp != NULL)
        {
            cout << temp->data << " ";
            temp = temp->next;
        }
        cout << endl;
    }

    bool isEmpty()
    {
        if (front == NULL)
        {
            return true;
        }
        else
        {
            return false;
        }
    }
};

int main()
{
    Node *newNode = new Node(5);
    Node *front = newNode;
    Node *rear = newNode;

    Queue queue;

    queue.enqueue(12);
    queue.enqueue(52);
    queue.enqueue(18);
    queue.enqueue(27);
    queue.enqueue(22);
    queue.enqueue(32);

    queue.printQueue();

    queue.deque();
    queue.deque();
    queue.deque();
    queue.deque();

    queue.printQueue();

    queue.deque();
    queue.printQueue();

    queue.deque();
    queue.printQueue();

    return 0;
}
