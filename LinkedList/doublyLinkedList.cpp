#include <iostream>
using namespace std;

class Node
{
public:
    int data;
    Node *previous;
    Node *next;

    Node(int data)
    {
        this->data = data;
        previous = NULL;
        next = NULL;
    }

    ~Node()
    {
        int value = this->data;
        if (next != NULL)
        {
            delete next;
            next = NULL;
        }
        cout << "Memory is freed for node with data : " << value << endl;
    }
};

void insertAtHead(Node *&head, int data)
{
    Node *temp = new Node(data);
    temp->next = head;
    if (head != NULL) // Ensure head is not NULL to avoid segmentation fault
    {
        head->previous = temp;
    }
    head = temp;
}

void insertAtTail(Node *&tail, int data)
{
    Node *temp = new Node(data);
    tail->next = temp;
    temp->previous = tail;
    tail = temp;
}

void insertAtPosition(Node *&tail, Node *&head, int position, int data)
{
    // Insertion at head
    if (position == 1)
    {
        insertAtHead(head, data);
        return;
    }

    Node *temp = head;
    int count = 1;

    while (count < position - 1)
    {
        temp = temp->next;
        count++;
    }

    // Insertion at tail
    if (temp->next == NULL)
    {
        insertAtTail(tail, data);
        return;
    }

    // Insertion at Position
    Node *NodeToInsert = new Node(data);
    NodeToInsert->next = temp->next;
    temp->next->previous = NodeToInsert;
    temp->next = NodeToInsert;
    NodeToInsert->previous = temp;
}

void deleteNode(Node *&head, int position)
{
    if (position == 1)
    {
        Node *temp = head;
        temp->next->previous = NULL;
        head = temp->next;
        temp->next = NULL;
        delete temp;
    }
    else
    {
        Node *current = head;
        Node *previous = head;
        int count = 1;
        while (count < position)
        {
            previous = current;
            current = current->next;
            count++;
        }

        current->previous = NULL;
        previous->next = current->next;
        current->next = NULL;
        delete current;
    }
}

void printDLL(Node *&head)
{
    Node *temp = head;
    while (temp != NULL) // Traverse until temp is NULL
    {
        cout << temp->data << " "; // Print current node's data
        temp = temp->next;         // Move to the next node
    }
    cout << endl;
}

int main()
{
    Node *newNode = new Node(5);
    cout << newNode->data << endl;
    cout << newNode->previous << endl;
    cout << newNode->next << endl;

    Node *head = newNode;
    Node *tail = newNode;

    insertAtHead(head, 12);
    insertAtHead(head, 18);
    insertAtHead(head, 25);
    insertAtHead(head, 32);
    insertAtHead(head, 40);
    printDLL(head);

    insertAtTail(tail, 48);
    printDLL(head);

    insertAtPosition(tail, head, 3, 57);
    printDLL(head);

    deleteNode(head, 1);
    printDLL(head);

    cout << "Data of head : " << head->data << endl;
    cout << "Data of tail : " << tail->data << endl;

    return 0;
}
