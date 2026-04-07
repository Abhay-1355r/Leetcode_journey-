class Solution {
public:
 vector<string> fun(int l,int r,int n,string binary,vector<string>&v){
 if(l==n&&r==n){
 v.push_back(binary);
 return v;
 }
 if(l==n&&r<l){
 binary+=")";
 fun(l,r+1,n,binary,v);
 }
 if(l==r){
 binary+="(";
 fun(l+1,r,n,binary,v);
 }
 if(r<l&&l<n){
 binary+="(";
 fun(l+1,r,n,binary,v);
 binary.pop_back();
 binary+=")";
 fun(l,r+1,n,binary,v);
 }
 return v;
 }
 vector<string> generateParenthesis(int n) {
 vector<string>v;
 string binary="";
 return fun(0,0,n,binary,v);
 }
};
