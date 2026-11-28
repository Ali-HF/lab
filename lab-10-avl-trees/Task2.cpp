/*
 * Lab 10 - Task 2
 * Given an integer array nums where the elements are sorted in ascending order,
 * convert it to a height-balanced binary search tree.
 *
 * Example:
 * Input:  nums = [-10,-3,0,5,9]
 * Output: [0,-3,9,-10,null,5]
 */

#include <iostream>
#include <vector>
#include <queue>

using namespace std;

class TreeNode
{
public:
    int val;
    TreeNode* left;
    TreeNode* right;

    TreeNode(int x) // initialize node with value
    {
        val = x;
        left = nullptr;
        right = nullptr;
    }
};

TreeNode* sortedArrayToBST(vector<int>& nums, int start, int end) // convert sorted array slice to height-balanced BST
{
    if (start > end)
    {
        return nullptr;
    }

    int mid = start + (end - start) / 2; // pick middle element to maintain balance
    TreeNode* root = new TreeNode(nums[mid]);

    root->left = sortedArrayToBST(nums, start, mid - 1); // construct left subtree
    root->right = sortedArrayToBST(nums, mid + 1, end); // construct right subtree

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
    vector<int> nums = {-10, -3, 0, 5, 9};

    cout << "Input: nums = [-10,-3,0,5,9]" << endl;

    TreeNode* root = sortedArrayToBST(nums, 0, nums.size() - 1); // convert to height-balanced BST

    cout << "Output: ";
    printLevelOrder(root);
}

