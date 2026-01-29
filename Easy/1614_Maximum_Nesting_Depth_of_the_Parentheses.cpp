class Solution {
public:
 int maxDepth(string s) {
 int n=s.size();
 int maxi=INT_MIN;
 int count=0;
 for(int i=0;i<n;i++){
 if(s[i]=='(')count++;
 maxi=max(count,maxi);
 if(s[i]==')')count--;
 maxi=max(count,maxi);
 }
 return maxi;
 }
};
