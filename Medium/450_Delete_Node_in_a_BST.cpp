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
 TreeNode* deleteNode(TreeNode* root, int key) {
 if(root==NULL)return root;

 if(root->val==key){
 if(root->right==NULL)return root->left;
 if(root->left==NULL)return root->right;
 TreeNode* lef=root->left;
 TreeNode* righ=root->right;

 while(righ!=NULL&&righ->left!=NULL)righ=righ->left;
 if(righ!=NULL)righ->left=lef;
 return root->right;
 }
 TreeNode* temp=root;
 TreeNode* prev=NULL;
 while(temp!=NULL&&temp->val!=key){
 prev=temp;
 if(temp->val==key)break;
 if(temp->val>key)temp=temp->left;
 else temp=temp->right;
 }
 if(prev!=NULL&&temp!=NULL&&prev->left==temp){
 TreeNode* lef=temp->left;
 TreeNode* righ=temp->right;
 if(lef==NULL){
 prev->left=righ;
 return root;
 }
 prev->left=lef;
 TreeNode* curr=prev->left;
 while(curr!=NULL&&curr->right!=NULL)curr=curr->right;
 curr->right=righ;
 }else if(temp!=NULL&&prev->right==temp){
 TreeNode* lef=temp->left;
 TreeNode* righ=temp->right;
 if(righ==NULL){
 prev->right=lef;
 return root;
 }
 prev->right=righ;
 TreeNode* curr=prev->right;
 while(curr!=NULL&&curr->left!=NULL)curr=curr->left;
 curr->left=lef;
 }
 return root;
 }
};
