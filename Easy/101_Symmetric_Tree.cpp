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
 bool isSymmetric(TreeNode* root) {
 if(root==NULL)return true;

 stack<TreeNode*>stl;
 stack<TreeNode*>str;
 stl.push(root->left);
 str.push(root->right);

 while(!stl.empty()&&!str.empty()){
 TreeNode* temp1 = stl.top();
 TreeNode* temp2 = str.top();
 stl.pop();
 str.pop();

 if(temp1==NULL && temp2==NULL)continue;
 if(temp1==NULL || temp2==NULL)return false;
 if (temp1->val != temp2->val) return false;

 stl.push(temp1->right);
 stl.push(temp1->left);
 str.push(temp2->left);
 str.push(temp2->right);
 }
 return true;
 }
};
