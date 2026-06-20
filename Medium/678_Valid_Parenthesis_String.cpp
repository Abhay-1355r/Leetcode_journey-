class Solution {
public:
 bool checkValidString(string s) {
 int a=0,b=0,c=0;
 for(int i=0;i<s.size();i++){
 if(s[i]=='(')a++;
 if(s[i]=='*')b++;
 if(s[i]==')')c++;
 if(a+b<c){
 return false;
 }
 
 }
 a=0,b=0,c=0;
 for(int i=s.size()-1;i>=0;i--){
 if(s[i]=='(')a++;
 if(s[i]=='*')b++;
 if(s[i]==')')c++;
 if(a>b+c){
 return false;
 }
 
 }
 return true;
 }
};
