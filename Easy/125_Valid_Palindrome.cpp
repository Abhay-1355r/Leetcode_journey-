class Solution {
public:
 bool checking(string &s,int i){
 if(i>=s.size()/2)return true;
 if(s[i]==s[s.size()-1-i]) return checking(s,i+1);
 else return false;
 }
 bool isPalindrome(string s) {
 string str="";
 for(int i=0;i<s.size();i++){
 if((s[i]<='z'&&s[i]>='a')||(s[i]<='Z'&&s[i]>='A')||(s[i]<='9'&&s[i]>='0'))str+=tolower(s[i]);
 }
 return checking(str,0);
 }
};
