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

class Stack
{
private:
    Node *top;

public:
    Stack()             
    {
        top = NULL;
    }

    void push(int data)
    {
        Node *newNode = new Node(data);
        if (newNode == NULL)
        {
            cout << "Stack Overflow!" << endl;
        }
        else
        {
            newNode->next = top;
            top = newNode;
        }
    }

    void pop()
    {
        if (isEmpty())
        {
            cout << "Stack underflow!" << endl;
        }
        else
        {
            Node *temp = top;
            top = top->next;
            delete temp;
        }
    }

    int peek()
    {
        if (isEmpty())
        {
            cout << "Stack underflow!" << endl;
        }
        else
        {
            return top->data;
        }
    }

    bool isEmpty()
    {
        if (top == NULL)
        {
            return true;
        }
        else
        {
            return false;
        }
    }

    ~Stack()
    {
        while (!isEmpty())
        {
            pop();
        }
    }
};

int main()
{
    Stack st;
    st.push(5);
    st.push(15);
    st.push(25);
    st.push(35);
    st.push(45);

    st.pop();
    st.pop();

    cout << st.peek() << endl;

    return 0;
}