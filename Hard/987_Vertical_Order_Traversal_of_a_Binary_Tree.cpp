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
 vector<vector<int>> verticalTraversal(TreeNode* root) {
 map<int,map<int,multiset<int>>>mpp;
 queue<pair<TreeNode*,pair<int,int>>>qu;
 qu.push({root,{0,0}});
 while(!qu.empty()){
 auto it = qu.front();
 qu.pop();
 TreeNode* temp=it.first;
 int x=it.second.first,y=it.second.second;
 mpp[x][y].insert(temp->val);
 if(temp->left)qu.push({temp->left,{x-1,y+1}});
 if(temp->right)qu.push({temp->right,{x+1,y+1}});
 }
 vector<vector<int>> ans;
 for(auto it1:mpp){
 vector<int>col;
 for(auto it2 : it1.second){
 col.insert(col.end(),it2.second.begin(),it2.second.end());
 }
 ans.push_back(col);
 }
 return ans;
 }
};


















