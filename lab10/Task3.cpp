/*
 * Lab 10 - Task 3
 * Given the head of a singly linked list where elements are sorted in ascending
 * order, convert it to a height-balanced binary search tree.
 *
 * Example:
 * Input:  head = [-10,-3,0,5,9]
 * Output: [0,-3,9,-10,null,5]
 */

#include <iostream>
#include <queue>

using namespace std;

struct ListNode
{
    int val;
    ListNode* next;

    ListNode(int x) // initialize singly linked list node
    {
        val = x;
        next = nullptr;
    }
};

class TreeNode
{
public:
    int val;
    TreeNode* left;
    TreeNode* right;

    TreeNode(int x) // initialize tree node
    {
        val = x;
        left = nullptr;
        right = nullptr;
    }
};

ListNode* getMiddle(ListNode* head, ListNode* tail) // find middle node using slow and fast pointers
{
    ListNode* slow = head;
    ListNode* fast = head;

    while (fast != tail && fast->next != tail)
    {
        slow = slow->next;
        fast = fast->next->next;
    }

    return slow;
}

TreeNode* sortedListToBST(ListNode* head, ListNode* tail) // recursively build height-balanced BST from linked list
{
    if (head == tail)
    {
        return nullptr;
    }

    ListNode* mid = getMiddle(head, tail); // middle node becomes root
    TreeNode* root = new TreeNode(mid->val);

    root->left = sortedListToBST(head, mid); // construct left subtree
    root->right = sortedListToBST(mid->next, tail); // construct right subtree

    return root;
}

void printLevelOrder(TreeNode* root) // print tree in level-order (BFS) format like [0,-3,9,-10,null,5]
{
    if (root == nullptr) // empty tree edge case
    {
        cout << "[]" << endl;
        return;
    }

    queue<TreeNode*> q; // queue for Breadth-First Search (level by level)
    q.push(root);

    cout << "[";
    bool first = true; // tracks whether we are printing the first element (for comma formatting)

    while (!q.empty())
    {
        TreeNode* curr = q.front();
        q.pop();

        if (!first) // print comma before every element except the first
        {
            cout << ",";
        }
        first = false;

        if (curr != nullptr) // valid node: print value and enqueue both children (even if null)
        {
            cout << curr->val;
            q.push(curr->left);
            q.push(curr->right);
        }
        else // null placeholder node (keeps tree structure aligned)
        {
            cout << "null";
        }

        // Check if any real (non-null) nodes remain in the queue;
        // if only nulls remain, stop early so trailing "null"s are not printed
        bool hasNonNull = false;
        queue<TreeNode*> temp = q; // copy queue so original q is not modified
        while (!temp.empty())
        {
            if (temp.front() != nullptr)
            {
                hasNonNull = true;
                break;
            }
            temp.pop();
        }

        if (!hasNonNull)
        {
            break;
        }
    }

    cout << "]" << endl;
}

int main()
{
    ListNode* head = new ListNode(-10); // construct sorted linked list: -10 -> -3 -> 0 -> 5 -> 9
    head->next = new ListNode(-3);
    head->next->next = new ListNode(0);
    head->next->next->next = new ListNode(5);
    head->next->next->next->next = new ListNode(9);

    cout << "Input: head = [-10,-3,0,5,9]" << endl;

    TreeNode* root = sortedListToBST(head, nullptr); // convert to height-balanced BST

    cout << "Output: ";
    printLevelOrder(root);
}

