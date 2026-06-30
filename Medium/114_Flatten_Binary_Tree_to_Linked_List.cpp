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
 void flatten(TreeNode* root) {
 if(root==nullptr)return;
 stack<TreeNode*>st;
 st.push(root);
 vector<TreeNode*>v;
 while(!st.empty()){
 TreeNode* node=st.top();
 st.pop();
 if(node->right)st.push(node->right);
 if(node->left)st.push(node->left);
 v.push_back(node);
 }
 for(int i=0;i<v.size()-1;i++){
 v[i]->right=v[i+1];
 v[i]->left=NULL;
 }
 }
};
