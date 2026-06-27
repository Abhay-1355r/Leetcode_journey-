class Solution {
public:
 string longestPrefix(string s) {
 vector<int>lps(s.size(),0);
 int ans=0;
 int i=1,length=0;
 while(i<s.size()){
 if(s[i]==s[length]){
 length++;
 lps[i]=length;
 i++;
 }
 else{
 if(length!=0){
 length=lps[length-1];
 }else{
 lps[i]=0;
 i++;
 }
 }
 }
 return s.substr(0,lps.back());
 }
};
