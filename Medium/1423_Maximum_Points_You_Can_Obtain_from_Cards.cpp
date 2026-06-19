class Solution {
public:
 int maxScore(vector<int>& v, int k) {
 int n=v.size();
 int dist=n-k;
 int sum=0;
 for(int i=0;i<dist;i++){
 sum+=v[i];
 }
 int ans=sum;
 for(int i=0;i<n-dist;i++){
 sum-=v[i];
 sum+=v[i+dist];
 ans=min(ans,sum);
 }
 int temp=0;
 for(int i=0;i<n;i++){
 temp+=v[i];
 }
 return temp-ans;
 }
};
