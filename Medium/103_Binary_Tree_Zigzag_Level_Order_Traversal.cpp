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
 vector<vector<int>> zigzagLevelOrder(TreeNode* root) {
 stack<TreeNode*> st1;
 stack<TreeNode*> st2;
 vector<vector<int>> ans;
 if(root==NULL)return ans;
 st1.push(root);
 int temp = 1;
 while (!st1.empty() || !st2.empty()) {
 vector<int> pre;
 if (temp == 1){
 while (!st1.empty()) {
 TreeNode* top=st1.top();
 pre.push_back(top->val);
 if (top->left != NULL)
 st2.push(top->left);
 if (top->right != NULL)
 st2.push(top->right);
 st1.pop();
 } 
 } else {
 while (!st2.empty()) {
 TreeNode* top=st2.top();
 pre.push_back(top->val);
 if (top->right != NULL)
 st1.push(top->right);
 if (top->left != NULL)
 st1.push(top->left);
 st2.pop();
 }
 }
 ans.push_back(pre);
 temp *= -1;
 }
 return ans;
 }
};
