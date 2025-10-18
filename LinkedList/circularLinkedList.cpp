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

void insertAtHead(Node *&head, Node *&tail, int data)
{
    Node *temp = new Node(data);
    if (head == NULL)
    {
        head = temp;
        tail = temp;
        tail->next = head;
    }
    else
    {
        temp->next = head;
        tail->next = temp;
        head = temp;
    }
}

void insertAtTail(Node *&head, Node *&tail, int data)
{
    Node *temp = new Node(data);
    if (head == NULL)
    {
        head = temp;
        tail = temp;
        tail->next = head;
    }
    else
    {
        tail->next = temp;
        temp->next = head;
        tail = temp;
    }
}

void insertAtPosition(Node *&tail, Node *&head, int position, int data)
{
    // Insertion at head
    if (position == 1)
    {
        insertAtHead(head, tail, data);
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
    if (temp->next == head)
    {
        insertAtTail(head, tail, data);
        return;
    }

    // Insertion at Position
    Node *NodeToInsert = new Node(data);
    NodeToInsert->next = temp->next;
    temp->next = NodeToInsert;
}

void deleteNode(Node *&head, Node *&tail, int position)
{
    if (head == NULL) // Case for an empty list
    {
        cout << "List is empty. Please insert some elements before deleting." << endl;
        return;
    }

    // Case 1: Deleting the first node (head)
    if (position == 1)
    {
        Node *temp = head;

        if (head->next == head) // Only one node in the list
        {
            head = NULL;
            tail = NULL;
        }
        else
        {
            head = head->next; // Move head to the next node
            tail->next = head; // Update the tail's next pointer to the new head
        }

        temp->next = NULL; // Disconnect the node
        delete temp;       // Free memory
    }
    else
    {
        // Case 2: Deleting a node other than the first one
        Node *current = head;
        Node *previous = NULL;
        int count = 1;

        while (count < position && current->next != head) // Traverse the list
        {
            previous = current;
            current = current->next;
            count++;
        }

        if (count < position) // Position is greater than the number of nodes
        {
            cout << "Invalid position! The list has fewer elements." << endl;
            return;
        }

        // Handle the case when deleting the last node
        if (current == tail)
        {
            tail = previous;   // Update the tail to the previous node
            tail->next = head; // Link the new tail to the head
        }
        else
        {
            previous->next = current->next; // Bypass the current node
        }

        current->next = NULL; // Disconnect the node
        delete current;       // Free memory
    }
}

void printCLL(Node *&head)
{
    if (head == NULL)
    {
        cout << "The list is empty!" << endl;
        return;
    }
    Node *temp = head;
    cout << temp->data << " ";
    temp = temp->next;

    while (temp != head)
    {
        cout << temp->data << " ";
        temp = temp->next;
    }
    cout << endl;
}

int main()
{
    Node *newNode = new Node(5);
    cout << newNode->data << endl;
    cout << newNode->next << endl;

    Node *head = newNode;
    Node *tail = newNode;

    insertAtHead(head, tail, 12);
    insertAtHead(head, tail, 18);
    insertAtHead(head, tail, 25);
    insertAtHead(head, tail, 32);
    insertAtHead(head, tail, 40);
    printCLL(head);

    insertAtTail(head, tail, 48);
    printCLL(head);

    insertAtPosition(tail, head, 3, 57);
    printCLL(head);

    deleteNode(head, tail, 1);
    printCLL(head);

    deleteNode(head, tail, 5);
    printCLL(head);

    cout << "Data of head : " << head->data << endl;
    cout << "Data of tail : " << tail->data << endl;

    return 0;
}