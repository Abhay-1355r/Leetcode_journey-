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
 int ans;
public:
 int isbst(TreeNode* root,bool &bst,int &mini,int &maxi){
 if(root==NULL) {
 mini=INT_MAX;
 maxi=INT_MIN;
 bst=true;
 return 0;
 }
 bool leftbst=false;
 int leftmini=INT_MAX,leftmax=INT_MIN;
 int leftsum=isbst(root->left,leftbst,leftmini,leftmax);
 bool rightbst=false;
 int rightmini=INT_MAX;int rightmax=INT_MIN;
 int rightsum=isbst(root->right,rightbst,rightmini,rightmax);
 if(leftbst&&rightbst&&root->val<rightmini&&root->val>leftmax){
 bst=true;
 mini=min(root->val,leftmini);
 maxi=max(root->val,rightmax);
 int current=root->val+leftsum+rightsum;
 ans = max(ans, current);
 return current;
 }
 bst=false;
 return 0;
 }
 int maxSumBST(TreeNode* root) {
 ans=0;
 bool bst;
 int mini,maxi;
 isbst(root,bst,mini,maxi);
 return max(ans,0);
 }
};
