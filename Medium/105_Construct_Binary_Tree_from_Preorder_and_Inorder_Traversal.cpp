class Solution {
public:
 TreeNode* pre(vector<int> &preorder, int prest, int preend,
 vector<int> &inorder, int inst, int inend, map<int, int> &mpp) {
 if (prest > preend || inst > inend)
 return NULL;
 TreeNode* root = new TreeNode(preorder[prest]);
 int left = mpp[root->val] - inst;
 ;
 root->left = pre(preorder, prest + 1, prest + left, inorder, inst,
 mpp[root->val] - 1, mpp);
 root->right = pre(preorder, prest + 1 + left, preend, inorder,
 mpp[root->val] + 1, inend, mpp);
 return root;
 }
 TreeNode* buildTree(vector<int>& preorder, vector<int>& inorder) {
 map<int, int> mpp;
 int n = preorder.size();
 for (int i = 0; i < inorder.size(); i++) {
 mpp[inorder[i]] = i;
 }
 TreeNode* root = pre(preorder, 0, n - 1, inorder, 0, n - 1, mpp);
 return root;
 }
};
