class Solution {
public:
 void lps(string s,vector<int>&v){
 int length=0,i=1;
 while(i<v.size()){
 if(s[i]==s[length]){
 length++;
 v[i]=length;
 i++;
 }else{
 if(length!=0){
 length=v[length-1];
 }else{
 v[i]=0;
 i++;
 }

 }
 }
 return;
 }
 int strStr(string haystack, string needle) {
 vector<int>compute_lps(needle.size(),0);
 lps(needle,compute_lps);
 int n=haystack.size();
 int m=needle.size();
 if(m==0)return 0;
 int i=0,j=0;
 while(n-i>=m-j){
 if(haystack[i]==needle[j]){
 i++;j++;
 }
 if(j==m)return i-j;
 else if(i<n&&haystack[i]!=needle[j]){
 if(j!=0)j=compute_lps[j-1];
 else i++;
 }
 }
 return -1;
 }
};
