#include <iostream>
#include <string.h>
using namespace std;

class Node
{
public:
    int Key;
    int height;
    Node *left;
    Node *right;
};

int height(Node *N)
{
    if (N == NULL)
    {
        return 0;
    }
    else
    {
        return N->height;
    }
}

void updateHeight(Node *N)
{
    if (N != NULL)
    {
        N->height = max(height(N->left), height(N->right)) + 1;
    }
}

int max(int a, int b)
{
    return (a > b) ? a : b;
}

Node *NewNode(int Key)
{
    Node *node = new Node();
    node->Key = Key;
    node->left = NULL;
    node->right = NULL;
    node->height = 1;

    return node;
}

Node *rightRotate(Node *y)
{
    Node *x = y->left;
    Node *T2 = x->right;

    x->right = y;
    y->left = T2;

    // update heights
    y->height = max(height(y->left), height(y->right)) + 1;
    x->height = max(height(x->left), height(x->right)) + 1;

    return y;
}

Node *leftRotate(Node *x)
{
    Node *y = x->left;
    Node *T2 = y->left;

    y->left = x;
    x->right = T2;

    // update heights
    x->height = max(height(x->left), height(x->right)) + 1;
    y->height = max(height(y->left), height(y->right)) + 1;

    return x;
}

int getBalance(Node *N)
{
    if (N == NULL)
    {
        return 0;
    }
    return height(N->left) - height(N->right);
}

Node *insert(Node *node, int Key)
{

    if (node == NULL)
    {
        return NewNode(Key);
    }
    if (Key < node->Key)
    {
        node->left = insert(node->left, Key);
    }
    if (Key > node->Key)
    {
        node->right = insert(node->right, Key);
    }
    else
    {
        return node;
    }

    node->height = max(height(node->left), height(node->right)) + 1;

    // If this node becomes unbalanced, then
    // there are 4 cases

    int balance = getBalance(node);

    // left left
    if (balance > 1 && Key < node->left->Key)
    {
        return rightRotate(node);
    }

    // left right
    if (balance > 1 && Key > node->left->Key)
    {
        node->left = leftRotate(node->left);
        return rightRotate(node);
    }

    // right right
    if (balance < -1 && Key > node->right->Key)
    {
        return leftRotate(node);
    }

    // right left

    if (balance < -1 && Key < node->right->Key)
    {
        node->right = rightRotate(node->right);
        return leftRotate(node);
    }

    return node;
}

Node *deleteNode(Node *node, int Key)
{

    if (node == NULL)
    {
        return NewNode(Key);
    }
    if (Key < node->Key)
    {
        node->left = insert(node->left, Key);
    }
    if (Key > node->Key)
    {
        node->right = insert(node->right, Key);
    }
    else
    {
        //node if  no child
        if (node->left=NULL)
        {
            Node* temp=node->right;
            delete node;
            node=temp;
            return temp;;
        }
        if (node->right=NULL)
        {
            Node* temp=node->left;
            delete node;
            node=temp;
            return temp;;
        }
        else{
            Node * temp=node->right;
            while (temp->left!=NULL)
            {
                temp=temp->left;
            }

            delete node;
            node->Key=temp->Key;
            node->right=deleteNode(node->right,temp->Key);
        }
    }

    if (node==NULL)
    {
        return node;
    }

    updateHeight(node);

    // If this node becomes unbalanced, then
    // there are 4 cases

    int balance = getBalance(node);

    // left left
    if (balance > 1 && Key < node->left->Key)
    {
        return rightRotate(node);
    }

    // left right
    if (balance > 1 && Key > node->left->Key)
    {
        node->left = leftRotate(node->left);
        return rightRotate(node);
    }

    // right right
    if (balance < -1 && Key > node->right->Key)
    {
        return leftRotate(node);
    }

    // right left

    if (balance < -1 && Key < node->right->Key)
    {
        node->right = rightRotate(node->right);
        return leftRotate(node);
    }

    return node;
}

int main()
{

    return 0;
}