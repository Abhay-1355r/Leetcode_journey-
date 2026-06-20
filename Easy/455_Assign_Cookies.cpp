class Solution {
public:
 int findContentChildren(vector<int>& g, vector<int>& s) {
 int n=g.size(),m=s.size(),ans=0;
 sort(g.begin(),g.end());
 sort(s.begin(),s.end());
 for(int i=0,j=0;i<n&&j<m;j++){
 if(g[i]<=s[j]){
 ans++;
 i++;
 }
 }
 return ans;
 }
};
