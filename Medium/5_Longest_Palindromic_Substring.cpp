class Solution {
public:
 string longestPalindrome(string s) {
 int n=s.size();
 int count=1;
 int start=0;
 for(int a=0;a<n;a++){
 int i=a,k=a;
 int maxi=1;
 while(i>=0 && k<n && s[i]==s[k]){
 i--;
 k++;
 }
 if(count<k-i-1) start=i+1;
 count=max(k-i-1,count);
 i=a,k=a+1;
 maxi=1;
 while(i>=0 && k<n && s[i]==s[k]){
 i--;
 k++;
 }
 if(count<k-i-1) start=i+1;
 count=max(k-i-1,count);
 }
 return s.substr(start,count);
 }
};
