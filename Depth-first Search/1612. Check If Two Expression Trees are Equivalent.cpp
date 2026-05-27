/**
 * Definition for a binary tree node.
 * struct Node {
 *     char val;
 *     Node *left;
 *     Node *right;
 *     Node() : val(' '), left(nullptr), right(nullptr) {}
 *     Node(char x) : val(x), left(nullptr), right(nullptr) {}
 *     Node(char x, Node *left, Node *right) : val(x), left(left), right(right) {}
 * };
 */
class Solution {
public:
    void calc(unordered_map<char, int>& M, Node* root)
    {
        if (!root) return;
        ++M[root->val];
        calc(M, root->left);
        calc(M, root->right);
    }
    bool checkEquivalence(Node* root1, Node* root2) {
        unordered_map<char, int> M1, M2;
        calc(M1, root1);
        calc(M2, root2);
        return M1 == M2;
    }
};
