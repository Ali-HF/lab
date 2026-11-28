/*
 * Lab 10 - Task 4
 * Given the root of a BST, find its diameter.
 */

#include <iostream>
#include <algorithm>

using namespace std;

class TreeNode
{
public:
    int val;
    TreeNode* left;
    TreeNode* right;

    TreeNode(int x) // initialize BST node
    {
        val = x;
        left = nullptr;
        right = nullptr;
    }
};

int calculateHeightAndDiameter(TreeNode* root, int& diameter) // compute height and update diameter
{
    if (root == nullptr)
    {
        return 0;
    }

    int leftHeight = calculateHeightAndDiameter(root->left, diameter); // height of left branch
    int rightHeight = calculateHeightAndDiameter(root->right, diameter); // height of right branch

    diameter = max(diameter, leftHeight + rightHeight); // longest path passing through current node

    return 1 + max(leftHeight, rightHeight); // return current subtree height
}

int getDiameter(TreeNode* root) // return diameter of BST
{
    int diameter = 0;
    calculateHeightAndDiameter(root, diameter);
    return diameter;
}

int main()
{
    TreeNode* root = new TreeNode(4); // construct sample BST
    root->left = new TreeNode(2);
    root->right = new TreeNode(6);
    root->left->left = new TreeNode(1);
    root->left->right = new TreeNode(3);

    cout << "BST nodes: 4, 2, 6, 1, 3" << endl;
    cout << "Diameter of the BST: " << getDiameter(root) << endl; // calculate and print diameter
}
