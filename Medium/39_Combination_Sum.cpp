class Solution {
public:
 vector<vector<int>>fun(int i,vector<int>& candidates, int target,vector<int>&vec,vector<vector<int>>&ans){
 if(target==0){
 ans.push_back(vec);
 return ans;
 }
 if(target>0&&i<candidates.size()){
 fun(i+1,candidates,target,vec,ans);
 target-=candidates[i];
 vec.push_back(candidates[i]);
 fun(i,candidates,target,vec,ans);
 vec.pop_back();
 }
 return ans;

 }
 vector<vector<int>> combinationSum(vector<int>& candidates, int target) {
 vector<int>vec;
 vector<vector<int>>ans;
 return fun(0,candidates,target,vec,ans);
 }
};
