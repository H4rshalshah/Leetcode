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
    TreeNode* buildTree(vector<int>& inorder, vector<int>& postorder) {
        unordered_map<int, int> inorderIndex;
        for (int i = 0; i < static_cast<int>(inorder.size()); ++i) {
            inorderIndex[inorder[i]] = i;
        }

        int postIdx = static_cast<int>(postorder.size()) - 1;
        return build(inorder, postorder, 0, static_cast<int>(inorder.size()) - 1, postIdx, inorderIndex);
    }

private:
    TreeNode* build(
        const vector<int>& inorder,
        const vector<int>& postorder,
        int inLeft,
        int inRight,
        int& postIdx,
        const unordered_map<int, int>& inorderIndex
    ) {
        if (inLeft > inRight) {
            return nullptr;
        }

        int rootVal = postorder[postIdx--];
        TreeNode* root = new TreeNode(rootVal);

        int mid = inorderIndex.at(rootVal);

        // Build right subtree first because postorder in reverse visits root -> right -> left.
        root->right = build(inorder, postorder, mid + 1, inRight, postIdx, inorderIndex);
        root->left = build(inorder, postorder, inLeft, mid - 1, postIdx, inorderIndex);

        return root;
    }
};