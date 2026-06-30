class Solution {
public:
 int numberOfSubstrings(string s) {
 int n=s.size();
 int hash[3]={-1,-1,-1};
 int ans=0,l=0;
 for(int i=0;i<n;i++){
 hash[s[i]-'a']=i;
 if(hash[0]>=0&&hash[1]>=0&&hash[2]>=0){
 ans+=1+min(hash[1],min(hash[0],hash[2]));
 }
 }
 return ans;
 }
};
