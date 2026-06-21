class Solution {
public:
 vector<vector<int>> merge(vector<vector<int>>& intervals) {
 int n=intervals.size();
 sort(intervals.begin(),intervals.end());
 vector<vector<int>>ans;
 int start=intervals[0][0],end=intervals[0][1];
 for(int i=0;i<n-1;i++){
 if(end>=intervals[i+1][0]){
 end=max(intervals[i+1][1],end);
 }else{
 ans.push_back({start,end});
 start=intervals[i+1][0];
 end=intervals[i+1][1];
 }
 }
 ans.push_back({start,end});
 return ans;
 }
};
