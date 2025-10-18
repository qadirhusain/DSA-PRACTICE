#include <iostream>
using namespace std;

class Stack
{
public:
    int top;
    int *arr;
    int size;

    Stack(int size)
    {
        this->size = size;
        arr = new int[size];
        top = -1;
    }

    int push(int element)
    {
        if (top < size - 1)
        {
            top++;
            arr[top] = element;
            return top;
        }
        else
        {
            cout << "Stack Overflow" << endl;
        }
    }

    void pop()
    {
        if (top >= 0)
        {
            top--;
        }
        else
        {
            cout << "Stack Underflow" << endl;
        }
    }

    int peek()
    {
        if (top >= 0 && top < size)
        {
            return arr[top];
        }
        else
        {
            cout << "Stack Underflow" << endl;
        }
    }

    bool isEmpty()
    {
        if (top == -1)
        {
            cout << "Stack Underflow" << endl;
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
    Stack st(5);
    cout << st.push(5) << endl;
    cout << st.push(15) << endl;
    cout << st.push(25) << endl;
    cout << st.push(35) << endl;
    cout << st.push(45) << endl;
    cout << st.push(55) << endl;

    cout << st.peek() << endl;

    st.pop();

    cout << st.peek() << endl;

    st.pop();

    return 0;
}
