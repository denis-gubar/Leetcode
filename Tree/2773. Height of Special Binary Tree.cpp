/**
 * Definition for a binary tree node.
 * struct TreeNode {
 *     int val;
 *     TreeNode *left;
 *     TreeNode *right;
 *     TreeNode() : val(0), left(nullptr), right(nullptr) {}
 *     TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 *     TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */
class Solution {
public:
    int heightOfTree(TreeNode* root, int level = 0) {
        if (!root) return level;
        if (root->left && root->right && root->right->left == root ||
            root->right && root->left && root->left->right == root)
            return level;
        return max(heightOfTree(root->left, level + 1), heightOfTree(root->right, level + 1));
    }
};
