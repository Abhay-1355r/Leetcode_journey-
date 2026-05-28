class Solution {
// private:
// void value1(TreeNode*root,int left,int &ans1){
// if(root==NULL)return ;
// ans1=max(ans1,left);
// value1(root->left,left+1,ans1);
// value1(root->right,left+1,ans1);
// }
// void value2(TreeNode*root,int left,int &ans2){
// if(root==NULL)return ;
// ans2=max(ans2,left);
// value2(root->left,left+1,ans2);
// value2(root->right,left+1,ans2);
// }
// int dia(TreeNode* root) {
// if(root==NULL)return 0;
// int ans1=0,ans2=0;
// value1(root->left,1,ans1);
// value2(root->right,1,ans2);
// return ans1+ans2;
// }
// public:
// void nv(TreeNode* root,int &ans){
// if(root==NULL)return;
// ans=max(ans,dia(root));
// nv(root->left,ans);
// nv(root->right,ans);
// return;
// }
// int diameterOfBinaryTree(TreeNode* root){
// if(root==NULL)return 0;
// int ans=0;
// nv(root,ans);
// return ans;
// }
private:
 int calc(TreeNode* root,int &ans){
 if(root==NULL)return 0;
 int l=calc(root->left,ans);
 int r=calc(root->right,ans);
 ans=max(ans,l+r);
 return 1+max(l,r);
 }
public:
 int diameterOfBinaryTree(TreeNode* root){
 if(root==NULL)return 0;
 int ans=0;
 calc(root,ans);
 return ans;
 }

};
