class Solution {
public:
 void findCombination(int ind, int target, vector<int>& arr,
 vector<vector<int>>& ans, vector<int>& ds) {
 if (target == 0) {
 ans.push_back(ds);
 return;
 }
 if (ind == arr.size() || arr[ind] > target)
 return;
 ds.push_back(arr[ind]);
 findCombination(ind + 1, target - arr[ind], arr, ans , ds);
 ds.pop_back();
 int nextInd = ind + 1;
 while (nextInd < arr.size() && arr[nextInd] == arr[ind])nextInd++;
 findCombination(nextInd, target, arr, ans, ds);
 }
 vector<vector<int>> combinationSum2(vector<int>& candidates, int target) {
 sort(candidates.begin(), candidates.end());
 vector<vector<int>> ans;
 vector<int> ds;
 findCombination(0, target, candidates, ans, ds);
 return ans;
 }
};
