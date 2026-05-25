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
// class Solution {
// private:
// void postorder(TreeNode*root,vector<int>&arr){
// if(root==NULL)return;
// postorder(root->left,arr);
// postorder(root->right,arr);
// arr.push_back(root->val);
// return;
// }
// public:
// vector<int> postorderTraversal(TreeNode* root) {
// vector<int>arr;
// postorder(root,arr);
// return arr;
// }
// };

//using 2 stack

// class Solution{
// public:
// vector<int>postorderTraversal(TreeNode*root){
// TreeNode* temp=root;
// stack<TreeNode*>st1;
// stack<int>st2;
// vector<int >ans;
// if(root==NULL)return ans;
// st1.push(root);
// while(true){
// TreeNode* temp1=st1.top();
// st1.pop();
// st2.push(temp1->val);
// if(temp1->left!=NULL)st1.push(temp1->left);
// if(temp1->right!=NULL)st1.push(temp1->right);
// if(st1.empty())break;
// }
// while(!st2.empty()){
// ans.push_back(st2.top());
// st2.pop();
// }
// return ans;
// }
// };

//using 1 stack

class Solution{
public:
 vector<int>postorderTraversal(TreeNode*root){
 TreeNode* temp=root;
 stack<TreeNode*>st1;
 vector<int >ans;
 if(root==NULL)return ans;
 st1.push(root);
 while(true){
 TreeNode* temp1=st1.top();
 ans.push_back(temp1->val);
 st1.pop();
 if(temp1->left!=NULL)st1.push(temp1->left);
 if(temp1->right!=NULL)st1.push(temp1->right);
 if(st1.empty())break;
 }
 reverse(ans.begin(),ans.end());
 return ans;
 }
};
