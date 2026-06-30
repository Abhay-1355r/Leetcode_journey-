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
 void hash(TreeNode*root,vector<int> &freq) {
 if (root == NULL) return;
 hash(root->left,freq);
 freq.push_back(root->val);
 hash(root->right,freq);
 return;
 }
public:
 bool findTarget(TreeNode* root, int k) {
 vector<int> freq;
 hash(root,freq);
 int i=0,j=freq.size()-1;
 while(i<j){
 if(freq[i]+freq[j]==k)return true;
 else if(freq[i]+freq[j]<k)i++;
 else j--;
 }
 return false;
 }
};
