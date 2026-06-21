class Solution {
public:
vector<vector<int>>insert(vector<vector<int>>&intervals,vector<int>&newInterval){
 int start = newInterval[0];
 int end = newInterval[1];
 vector<vector<int>> ans;
 int i = 0;
 for (; i < intervals.size(); i++) {
 if (intervals[i][1] < start) {
 ans.push_back(intervals[i]);
 } else {
 start = min(start, intervals[i][0]);
 break;
 }
 }
 int temp = i;
 for ( ; i < intervals.size() ; i++) {
 if (intervals[i][0] <= end) {
 end=max(end , intervals[i][1]);
 }else{
 break;
 }
 }
 ans.push_back({start, end});
 for (; i < intervals.size(); i++) {
 ans.push_back(intervals[i]);
 }
 return ans;
 }
};
