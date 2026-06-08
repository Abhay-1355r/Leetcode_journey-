class Solution {
private:
 bool ispalindrome(string &s,int t,int j){
 while(t<j){
 if(s[t]!=s[j])return false;
 t++;
 j--;
 }
 return true;
 }
public:
 int countSubstrings(string s) {
 int n=s.size();
 int ans=n;
 for(int length=2;length<=n;length++){
 for(int i=0;i<n-length+1;i++){
 if(ispalindrome(s,i,i+length-1))ans++;
 }
 }
 return ans;
 }
};
