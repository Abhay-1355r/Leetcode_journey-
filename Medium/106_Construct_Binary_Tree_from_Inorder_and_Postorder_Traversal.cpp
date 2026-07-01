/**
 * Definition for a binary tree node.
 * struct TreeNode {
 * int val;
 * TreeNode *left;
 * TreeNode *right;
 * TreeNode() : val(0), left(nullptr), right(nullptr) {}
 * TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 * TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left),
 * right(right) {}
 * };
 */
class Solution {
public:
 TreeNode* tree(vector<int>& inorder, int inst, int inend,
 vector<int>& postorder, int post, int poend,
 unordered_map<int, int>& mpp) {
 if (inst > inend || post > poend)
 return NULL;
 TreeNode* root = new TreeNode(postorder[poend]);
 int position = mpp[root->val];
 int left = position - inst;
 root->left =
 tree(inorder, inst, position - 1, postorder, post, post + left - 1, mpp);
 root->right =
 tree(inorder, position + 1, inend, postorder, post+left, poend - 1, mpp);
 return root;
 }
 TreeNode* buildTree(vector<int>& inorder, vector<int>& postorder) {
 unordered_map<int, int> mpp;
 int n = inorder.size();
 for (int i = 0; i < inorder.size(); i++)
 mpp[inorder[i]] = i;
 TreeNode* root = tree(inorder, 0, n - 1, postorder, 0, n - 1,mpp);
 return root;
 }
};
