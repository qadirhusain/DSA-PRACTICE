#include <iostream>
#include <queue>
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
        left = right = NULL;
    }
};

Node *insertIntoBST(Node *root, int data)
{
    if (root == NULL)
    {
        root = new Node(data);
    }

    if (data < root->data)
    {
        root->left = insertIntoBST(root->left, data);
    }
    if (data > root->data)
    {
        root->right = insertIntoBST(root->right, data);
    }

    return root;
}

Node *buildBST()
{
    Node *root = NULL;
    cout << "Enter the data to be inserted into BST : " << endl;

    while (true)
    {
        int data;
        cin >> data;

        if (data == -1)
        {
            break;
        }

        root = insertIntoBST(root, data);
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
}

void preOrder(Node *root)
{

    if (root == NULL)
    {
        return;
    }

    cout << root->data << " ";

    preOrder(root->left);

    preOrder(root->right);
}

void postOrder(Node *root)
{

    if (root == NULL)
    {
        return;
    }

    preOrder(root->left);

    preOrder(root->right);

    cout << root->data << " ";
}

void inOrder(Node *root)
{

    if (root == NULL)
    {
        return;
    }

    preOrder(root->left);

    cout << root->data << " ";

    preOrder(root->right);
}

int main()
{
    Node *root = buildBST();

    cout << "Pre Order Traversal: " << endl;
    preOrder(root);
    cout << endl;

    cout << "Post Order Traversal: " << endl;
    postOrder(root);
    cout << endl;

    cout << "In Order Traversal: " << endl;
    inOrder(root);
    cout << endl;

    cout << "Level Order Traversal: " << endl;
    levelOrderTraversal(root);
    cout << endl;

    return 0;
}
