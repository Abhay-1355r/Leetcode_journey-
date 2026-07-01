/**
 * Definition for a binary tree node.
 * struct TreeNode {
 * int val;
 * TreeNode *left;
 * TreeNode *right;
 * TreeNode(int x) : val(x), left(NULL), right(NULL) {}
 * };
 */
class Solution {
public:
 void mapping(unordered_map<TreeNode*,TreeNode*>&mpp,TreeNode*root){
 if(root==NULL)return;
 queue<TreeNode*>st;
 st.push(root);
 while(!st.empty()){
 TreeNode*node=st.front();
 st.pop();
 if(node->left)mpp[node->left]=node;
 if(node->right)mpp[node->right]=node;
 if(node->left)st.push(node->left);
 if(node->right)st.push(node->right);
 }
 }
 vector<int> distanceK(TreeNode* root, TreeNode* target, int k) {
 unordered_map<TreeNode*,TreeNode*>mpp;
 mapping(mpp,root);
 unordered_map<TreeNode*,bool>visited;
 queue<TreeNode*>qu;
 qu.push(target);
 visited[target]=true;
 int level=0;
 while(true){
 int n=qu.size();
 if(level++==k)break;
 for(int i=0;i<n;i++){
 TreeNode* temp=qu.front();qu.pop();
 if(temp->left&&!visited[temp->left]){
 qu.push(temp->left);
 visited[temp->left]=true;
 }
 if(temp->right&&!visited[temp->right]){
 qu.push(temp->right);
 visited[temp->right]=true;
 }
 if(mpp[temp]&&!visited[mpp[temp]]){
 qu.push(mpp[temp]);
 visited[mpp[temp]]=true;
 }
 }
 }
 vector<int>ans;
 while(!qu.empty()){
 ans.push_back(qu.front()->val);
 qu.pop();
 }
 return ans;
 }
};
