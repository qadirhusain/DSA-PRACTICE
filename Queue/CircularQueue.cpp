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
        front = -1;
        rear = -1;
    }

    ~Queue()
    {
        delete[] arr; // Free the allocated memory
    }

    // Enqueue: Insert an element at the rear
    void enque(int data)
    {
        // Check if the queue is full (rear == front - 1)
        if ((rear == front - 1) || (front == 0 && rear == size - 1))
        {
            cout << "Queue is full. Cannot insert element into queue." << endl;
            return;
        }
        else if (front == -1) // First element to be inserted
        {
            front = rear = 0;
        }
        else if (rear == size - 1) // Wrap-around case
        {
            rear = 0;
        }
        else
        {
            rear++;
        }
        arr[rear] = data; // Add the element to the queue
    }

    // Dequeue: Remove an element from the front
    void deque()
    {
        if (front == -1)
        {
            cout << "Queue is empty. Cannot pop element from queue." << endl;
            return;
        }
        else if (front == rear)
        {
            front = rear = -1;
        }
        else if (front == size - 1)
        {
            front = 0;
        }
        else
        {
            front++;
        }
    }

    // Print the queue elements
    void printQueue()
    {
        if (front == -1) // Queue is empty
        {
            cout << "Queue is empty." << endl;
            return;
        }

        cout << "Queue elements: ";
        if (rear >= front) // No wrapping
        {
            for (int i = front; i <= rear; i++)
            {
                cout << arr[i] << " ";
            }
        }
        else // Wrapping case
        {
            for (int i = front; i < size; i++)
            {
                cout << arr[i] << " ";
            }
            for (int i = 0; i <= rear; i++)
            {
                cout << arr[i] << " ";
            }
        }
        cout << endl;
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

    // Dequeue elements
    queue.deque();
    queue.deque();
    queue.deque();
    queue.deque();

    // Print queue after dequeuing
    queue.printQueue();

    return 0;
}
