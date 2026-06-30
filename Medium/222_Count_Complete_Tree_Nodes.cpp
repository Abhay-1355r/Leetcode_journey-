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
public:
 int countNodes_non_optimal(TreeNode* root) {
 if(root==NULL)return 0;
 int ans=0;
 stack<TreeNode*>st;
 st.push(root);
 while(!st.empty()){
 TreeNode* node=st.top();
 st.pop();
 ans++;
 if(node->left)st.push(node->left);
 if(node->right)st.push(node->right);
 }
 return ans;
 }
 int lheight(TreeNode*root){
 if(root==NULL)return 0;
 return 1+lheight(root->left);
 }
 int rheight(TreeNode*root){
 if(root==NULL)return 0;
 return 1+rheight(root->right);
 }
 int countNodes(TreeNode*root){
 if(root==NULL)return 0;
 int lh=lheight(root);
 int rh=rheight(root);
 if(lh==rh){
 return (1<<lh)-1;
 }
 return 1+countNodes(root->left)+countNodes(root->right);
 }
};
