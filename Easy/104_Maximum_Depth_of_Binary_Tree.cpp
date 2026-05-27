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
 void maxi(TreeNode* root,int &ans,int counter){
 if(root==NULL)return;
 ans=max(ans,counter);
 maxi(root->left,ans,counter+1);
 maxi(root->right,ans,counter+1);
 return;
 }
public:
 int maxDepth(TreeNode* root) {
 if(root==NULL)return 0;
 int ans=0;
 maxi(root,ans,0);
 return ans+1;
 }
};
