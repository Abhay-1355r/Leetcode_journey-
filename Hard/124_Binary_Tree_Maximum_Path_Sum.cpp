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
int init = [] {
 std::ios_base::sync_with_stdio(false);
 std::cin.tie(NULL);
 std::cout.tie(NULL);
 return 0;
}();
class Solution {
 int ans(TreeNode* root,int &maxi){
 if(root==NULL)return 0;
 int l=max(0,ans(root->left,maxi));
 int r=max(0,ans(root->right,maxi));
 maxi=max(maxi,l+r+root->val);
 return root->val + max(l, r);//<-
 }
public:
 int maxPathSum(TreeNode* root) {
 if(root==NULL)return 0;
 int maxi=INT_MIN;
 int value=ans(root,maxi);
 return maxi;
 }
};
