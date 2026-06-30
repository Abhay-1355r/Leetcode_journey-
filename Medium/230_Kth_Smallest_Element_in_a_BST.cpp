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
 int kthSmallest(TreeNode* root, int k) {
 stack<TreeNode*>st;
 TreeNode* node=root;
 int count=1;
 vector<int>v;
 while(true){
 if(node!=NULL){
 st.push(node);
 node=node->left;
 count++;
 }else{
 if(st.empty())break;
 node=st.top();
 v.push_back(node->val);
 if(v.size()==k)return v.back();
 st.pop();
 node=node->right;
 }
 }
 return st.top()->val;
 }
};









