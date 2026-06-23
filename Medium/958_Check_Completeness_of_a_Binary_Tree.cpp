/**
 * Definition for a binary tree node.
 * struct TreeNode {
 * int val;
 * TreeNode *left;
 * TreeNode *right;
 * TreeNode() : val(0), left(nullptr), right(nullptr) {}
 * TreeNode(int x) : val(x), left(nullptr), right(nullptr) {}
 * TreeNode(int x, TreeNode *left, TreeNode *right) : val(x), left(left), right(right) {}
 * };
 */

class Solution {
private:
 int count(TreeNode* root){
 if (root==NULL)return 0;
 return 1+count(root->left)+count(root->right);
 }
 bool fun(TreeNode* root,int i,int count){
 if(root==NULL)return true;
 else if(i>=count)return false;
 else{
 return fun(root->left,2*i+1,count)&&fun(root->right,2*i+2,count);
 }
 }
public:
 bool isCompleteTree(TreeNode* root) {
 int size=count(root);
 return fun(root,0,size);
 }
};
