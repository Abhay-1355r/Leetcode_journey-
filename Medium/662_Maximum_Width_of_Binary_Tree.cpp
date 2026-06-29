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
 int widthOfBinaryTree(TreeNode* root) {
 long long ans=0;
 if(root==NULL)return ans;
 queue<pair<TreeNode*,long long>>qu;
 qu.push({root,0});
 while(!qu.empty()){
 int n=qu.size();
 long long mini=qu.front().second;
 long long leftmost,rightmost;
 for(int i=0;i<n;i++){
 auto it=qu.front();
 TreeNode* node=it.first;
 long long x=it.second-mini;
 qu.pop();
 if(i==0)leftmost=x;
 if(i==n-1)rightmost=x;
 if(node->left)qu.push({node->left,2*x});
 if(node->right)qu.push({node->right,2*x+1});
 }
 ans=max(rightmost-leftmost+1,ans);
 }
 return ans;
 }
};
