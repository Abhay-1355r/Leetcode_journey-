/**
 * Definition for a binary tree node.
 * struct TreeNode {
 * int val;
 * TreeNode *left;
 * TreeNode *right;
 * TreeNode(int x) : val(x), left(NULL), right(NULL) {}
 * };
 */
class Codec {
public:

 // Encodes a tree to a single string.
 string serialize(TreeNode* root) {
 string s="";
 if(root==NULL)return s;
 queue<TreeNode*>qu;
 qu.push(root);
 while(!qu.empty()){
 int n=qu.size();
 TreeNode* node=qu.front();
 qu.pop();
 if(node==NULL)s+="#,";
 else s+=to_string(node->val)+",";
 if(node!=NULL){
 qu.push(node->left);
 qu.push(node->right);
 }
 }
 return s;
 }

 // Decodes your encoded data to tree.
 TreeNode* deserialize(string data) {
 if(data.size()==0)return NULL;
 stringstream s(data);
 string str;
 getline(s,str,',');
 TreeNode* root=new TreeNode(stoi(str));
 queue<TreeNode*>q;
 q.push(root);
 while(!q.empty()){
 TreeNode* node = q.front();
 q.pop();
 getline(s,str,',');
 if(str=="#"){
 node->left=NULL;
 }else{
 TreeNode* rootleft=new TreeNode(stoi(str));
 node->left=rootleft;
 q.push(rootleft);
 }
 getline(s,str,',');
 if(str=="#"){
 node->right=NULL;
 }else{
 TreeNode* rootright=new TreeNode(stoi(str));
 node->right=rootright;
 q.push(rootright);
 } 
 }
 return root;
 }
};

// Your Codec object will be instantiated and called as such:
// Codec ser, deser;
// TreeNode* ans = deser.deserialize(ser.serialize(root));
