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
 TreeNode* insertIntoBST(TreeNode* root, int val) {
 TreeNode* temp=new TreeNode(val);
 if(root==NULL)return temp;
 TreeNode* it=root;
 while(true){
 if(it->right==NULL&&it->val<val){
 it->right=temp;
 return root;
 }
 if(it->left==NULL&&it->val>val){
 it->left=temp;
 return root;
 }
 if(it->val<val && it->right!=NULL)it=it->right;
 else if(it->val>val && it->left!=NULL)it=it->left;
 }
 return root;
 }
};
