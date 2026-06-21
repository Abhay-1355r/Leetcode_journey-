class Solution {
public:
 int eraseOverlapIntervals(vector<vector<int>>& intervals) {
 int n=intervals.size();
 int ans=0,curr=INT_MIN;
 vector<pair<pair<int,int>,int>>vp(n);
 for(int i=0;i<n;i++){
 vp[i].first.first=intervals[i][1];
 vp[i].first.second=i;
 vp[i].second=intervals[i][0];
 }
 sort(vp.begin(),vp.end());
 for(int i=0;i<n;i++){
 if(curr<=vp[i].second){
 ans++;
 curr=vp[i].first.first;
 }
 }
 return n-ans;

 }
};
