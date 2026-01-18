class Solution {
public:
 string removeOuterParentheses(string s) {
 int n=s.size();
 int level=0;
 string str="";
 for(int i=0;i<n;i++){
 if(s[i]=='('){
 if(level>0)str+='(';
 level++;
 }else{
 level--;
 if(level>0)str+=")";
 }
 }
 return str;
 }
};
