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
 vector<int> rightSideView(TreeNode* root) {
 vector<int>ans;
 if(root==NULL)return ans;
 queue<TreeNode*>st;
 st.push(root);
 while(!st.empty()){
 ans.push_back(st.front()->val);
 queue<TreeNode*>temp;
 int n=st.size();
 while(n--){
 if(st.front()->right!=NULL)st.push(st.front()->right);
 if(st.front()->left!=NULL)st.push(st.front()->left);
 st.pop();
 }
 // st=temp;
 }
 return ans;
 }
};
