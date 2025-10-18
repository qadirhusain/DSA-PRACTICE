#include <iostream>
#include <queue>
#include <stack>
using namespace std;

class Node
{
public:
    int data;
    Node *left;
    Node *right;
    Node(int data)
    {
        this->data = data;
        right = NULL;
        left = NULL;
    }
};

Node *buildTreeIteratively(Node *root)
{
    cout << "Enter the data: " << endl;
    int data;
    cin >> data;

    if (data == -1)
    {
        return NULL;
    }

    root = new Node(data);

    queue<Node *> q;
    q.push(root);

    while (!q.empty())
    {
        Node *temp = q.front();
        q.pop();

        cout << "Enter data to the left child of " << temp->data << endl;
        int leftData;
        cin >> leftData;

        if (leftData != -1)
        {
            temp->left = new Node(leftData);
            q.push(temp->left);
        }

        cout << "Enter data to the right child of " << temp->data << endl;
        int rightData;
        cin >> rightData;

        if (rightData != -1)
        {
            temp->right = new Node(rightData);
            q.push(temp->right);
        }
    }

    return root;
}

void levelOrderTraversal(Node *root)
{
    if (root == NULL)
    {
        return;
    }

    queue<Node *> q;
    q.push(root);
    q.push(NULL);

    while (!q.empty())
    {
        Node *temp = q.front();
        q.pop();

        if (temp == NULL)
        {
            cout << endl;

            if (!q.empty())
            {
                q.push(NULL);
            }
        }
        else
        {
            cout << temp->data << " ";

            if (temp->left != NULL)
            {
                q.push(temp->left);
            }

            if (temp->right != NULL)
            {
                q.push(temp->right);
            }
        }
    }
}

void inOrderTraversalIteratively(Node *root)
{
    if (root == NULL)
    {
        return;
    }

    stack<Node *> st;
    Node *current = root;

    while (current != NULL || !st.empty())
    {

        while (current != NULL)
        {
            st.push(current);
            current = current->left;
        }

        current = st.top();
        st.pop();

        cout << current->data << " ";

        current = current->right;
    }
}

void preOrderTraversalIteratively(Node *root)
{
    if (root == NULL)
    {
        return;
    }

    stack<Node *> st;
    st.push(root);

    while (!st.empty())
    {
        Node *current = st.top();
        st.pop();

        cout << current->data << " ";

        if (current->right != NULL)
        {
            st.push(current->right);
        }
        if (current->left != NULL)
        {
            st.push(current->left);
        }
    }
}

void postOrderTraversalIteratively(Node *root)
{
    if (root == NULL)
    {
        return;
    }

    stack<Node *> st;
    Node *current = root;
    Node *lastVisited = NULL;

    while (!st.empty() || current != NULL)
    {
        if (current != NULL)
        {
            st.push(current);
            current = current->left;
        }
        else
        {
            Node *topNode = st.top();

            if (topNode->right != NULL && lastVisited != topNode->right)
            {
                current = topNode->right;
            }
            else
            {
                cout << topNode->data << " ";
                st.pop();
                lastVisited = topNode;
            }
        }
    }
}

void buildTreeFromLevelOrder(Node *root)
{
    queue<Node *> q;
    cout << "Enter data for root : " << endl;
    int data;
    cin >> data;
    root = new Node(data);
    q.push(root);

    while (!q.empty())
    {
        Node *temp = q.front();
        q.pop();

        cout << "Enter left node for " << temp->data << endl;
        int leftData;
        cin >> leftData;

        if (leftData != -1)
        {
            temp->left = new Node(leftData);
            q.push(temp->left);
        }

        cout << "Enter right node for " << temp->data << endl;
        int rightData;
        cin >> rightData;

        if (rightData != -1)
        {
            temp->right = new Node(rightData);
            q.push(temp->right);
        }
    }
}

int binaryTreeHeightIteratively(Node *root)
{
    if (root == NULL)
    {
        return 0;
    }

    queue<Node *> q;
    q.push(root);
    q.push(NULL);

    int height = 0;

    while (!q.empty())
    {
        Node *temp = q.front();
        q.pop();

        if (temp == NULL)
        {
            height++;

            if (!q.empty())
            {
                q.push(NULL);
            }
        }
        else
        {
            if (temp->left)
            {
                q.push(temp->left);
            }

            if (temp->right)
            {
                q.push(temp->right);
            }
        }
    }

    return height;
}

int main()
{
    Node *root = NULL;
    root = buildTreeIteratively(root);

    // buildTreeFromLevelOrder(root);

    // 1 3 7 11 13 17 19 -1 -1 -1 -1 -1 -1 -1 -1
    cout << "Level Order Traversal : " << endl;
    levelOrderTraversal(root);

    cout << "PreOrder Traversal : " << endl;
    preOrderTraversalIteratively(root);

    cout << endl;

    cout << "InOrder Traversal : " << endl;
    inOrderTraversalIteratively(root);
    // 11

    cout << endl;

    cout << "PostOrder Traversal : " << endl;
    postOrderTraversalIteratively(root);

    cout << endl;

    int height = binaryTreeHeightIteratively(root);
    cout << "Height of the binary tree is : " << height << endl;

    return 0;
}