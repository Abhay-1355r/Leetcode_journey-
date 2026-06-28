class Solution {
private:
 vector<int> LPS(string s){
 int n=s.size();
 vector<int>lps(n,0);
 if(s=="")return lps;
 int len=0,i=1;
 while(i<n){
 if(s[len]==s[i]){
 len++;
 lps[i]=len;
 i++;
 }else{
 if(len!=0){
 len=lps[len-1];
 }else{
 i++;
 }
 }
 }
 return lps;
 }
public:
 string shortestPalindrome(string s) {
 int n=s.size();
 int maxi=INT_MIN;
 string revstr=s;
 reverse(revstr.begin(),revstr.end());
 vector<int>lps=LPS(s+"*"+revstr);
 maxi=lps.back();
 return revstr.substr(0,n-maxi)+s;
 }
};
