/*
 * Lab 10 - Task 1
 * Complete implementation of AVL tree given in Example 01 by implementing
 * Insert and Delete methods.
 */

#include <iostream>
#include <algorithm>

using namespace std;

class AVLTree
{
private:
    struct Node
    {
        int key;
        Node* left;
        Node* right;
        int height;

        Node(int k) // initialize node with key and height 1
        {
            key = k;
            left = nullptr;
            right = nullptr;
            height = 1;
        }
    };

    Node* root;

    int height(Node* node) // return node height or 0 if null
    {
        if (node != nullptr)
        {
            return node->height;
        }
        else
        {
            return 0;
        }
    }

    int balanceFactor(Node* node) // calculate balance factor (left - right)
    {
        if (node != nullptr)
        {
            return height(node->left) - height(node->right);
        }
        else
        {
            return 0;
        }
    }

    void updateHeight(Node* node) // recalculate height based on children
    {
        node->height = 1 + max(height(node->left), height(node->right));
    }

    Node* rotateRight(Node* y) // perform right rotation (LL case)
    {
        Node* x = y->left;
        Node* T2 = x->right;

        x->right = y;
        y->left = T2;

        updateHeight(y);
        updateHeight(x);

        return x;
    }

    Node* rotateLeft(Node* x) // perform left rotation (RR case)
    {
        Node* y = x->right;
        Node* T2 = y->left;

        y->left = x;
        x->right = T2;

        updateHeight(x);
        updateHeight(y);

        return y;
    }

    Node* balance(Node* node) // rebalance node using appropriate rotations
    {
        if (node == nullptr)
        {
            return nullptr;
        }

        updateHeight(node);
        int bf = balanceFactor(node);

        if (bf > 1) // left heavy
        {
            if (balanceFactor(node->left) < 0) // left-right case
            {
                node->left = rotateLeft(node->left);
            }
            return rotateRight(node); // left-left case
        }

        if (bf < -1) // right heavy
        {
            if (balanceFactor(node->right) > 0) // right-left case
            {
                node->right = rotateRight(node->right);
            }
            return rotateLeft(node); // right-right case
        }

        return node;
    }

    Node* minValueNode(Node* node) // find smallest node in subtree
    {
        Node* current = node;
        while (current && current->left != nullptr)
        {
            current = current->left;
        }
        return current;
    }

    Node* insert(Node* node, int key) // recursive AVL insert with rebalancing
    {
        if (node == nullptr)
        {
            return new Node(key);
        }

        if (key < node->key)
        {
            node->left = insert(node->left, key);
        }
        else if (key > node->key)
        {
            node->right = insert(node->right, key);
        }
        else
        {
            return node; // duplicate keys not inserted
        }

        return balance(node);
    }

    Node* deleteNode(Node* node, int key) // recursive AVL delete with rebalancing
    {
        if (node == nullptr)
        {
            return nullptr;
        }

        if (key < node->key)
        {
            node->left = deleteNode(node->left, key);
        }
        else if (key > node->key)
        {
            node->right = deleteNode(node->right, key);
        }
        else
        {
            if (node->left == nullptr || node->right == nullptr) // 0 or 1 child
            {
                Node* temp = nullptr;
                if (node->left != nullptr)
                {
                    temp = node->left;
                }
                else
                {
                    temp = node->right;
                }

                if (temp == nullptr) // no child (leaf)
                {
                    temp = node;
                    node = nullptr;
                }
                else // one child
                {
                    *node = *temp; // copy child contents
                }
                delete temp;
            }
            else // two children
            {
                Node* temp = minValueNode(node->right);
                node->key = temp->key;
                node->right = deleteNode(node->right, temp->key);
            }
        }

        if (node == nullptr)
        {
            return nullptr;
        }

        return balance(node);
    }

    void inOrder(Node* node) // in-order traversal
    {
        if (node == nullptr)
        {
            return;
        }
        inOrder(node->left);
        cout << node->key << " ";
        inOrder(node->right);
    }

public:
    AVLTree()
    {
        root = nullptr;
    }

    void insert(int key)
    {
        root = insert(root, key);
    }

    void deleteKey(int key)
    {
        root = deleteNode(root, key);
    }

    void inOrder()
    {
        inOrder(root);
        cout << endl;
    }
};

int main()
{
    AVLTree tree;

    tree.insert(10); // insert keys
    tree.insert(20);
    tree.insert(30);
    tree.insert(40);
    tree.insert(50);
    tree.insert(25);

    cout << "In-order traversal before deletion: ";
    tree.inOrder();

    tree.deleteKey(20); // delete key
    tree.deleteKey(30); // delete key


    cout << "In-order traversal after deleting 20: ";
    tree.inOrder();
}
