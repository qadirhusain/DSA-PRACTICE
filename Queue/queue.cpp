#include <iostream>
using namespace std;

class Queue
{
public:
    int *arr;
    int size;
    int front;
    int rear;

    Queue(int size)
    {
        this->size = size;
        arr = new int[size];
        front = 0;
        rear = 0;
    }

    ~Queue()
    {
        delete[] arr; // Free the allocated memory
    }

    // Enqueue: Insert an element at the rear
    void enque(int data)
    {
        if (isFull())
        {
            cout << "Queue is full. Cannot insert element into queue." << endl;
            return;
        }

        arr[rear] = data;
        rear++;
    }

    // Dequeue: Remove an element from the front
    void deque()
    {
        if (isEmpty())
        {
            cout << "Queue is empty. Cannot pop element from queue." << endl;
            return;
        }

        front++; // Move the front pointer

        // Reset queue if it becomes empty
        if (front == rear)
        {
            front = 0;
            rear = 0;
        }
    }

    // Print the queue elements
    void printQueue()
    {
        if (isEmpty())
        {
            cout << "Queue is empty." << endl;
            return;
        }

        cout << "Queue elements: ";
        for (int i = front; i < rear; i++) // Loop until rear (exclusive)
        {
            cout << arr[i] << " ";
        }
        cout << endl;
    }

    // Check if the queue is empty
    bool isEmpty()
    {
        return front == rear;
    }

    // Check if the queue is full
    bool isFull()
    {
        return rear == size;
    }
};

int main()
{
    Queue queue(5);

    // Enqueue elements
    queue.enque(5);
    queue.enque(12);
    queue.enque(20);
    queue.enque(28);
    queue.enque(35);

    // Print queue
    queue.printQueue();

    // Dequeue two elements
    queue.deque();
    queue.deque();
    queue.deque();
    queue.deque();

    // Print queue after dequeuing
    queue.printQueue();

    return 0;
}
