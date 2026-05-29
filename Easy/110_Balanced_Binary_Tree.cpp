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
 int calc(TreeNode* root,int &ans){
 if(root==NULL)return 0;
 int l=calc(root->left,ans);
 int r=calc(root->right,ans);
 ans=max(ans,abs(l-r));
 return 1+max(l,r);
 }
public:
 bool isBalanced(TreeNode* root) {
 if(root==NULL)return true ;
 int ans=0;
 int height=calc(root,ans);
 if(ans>=2)return false;
 return true;
 }
};
