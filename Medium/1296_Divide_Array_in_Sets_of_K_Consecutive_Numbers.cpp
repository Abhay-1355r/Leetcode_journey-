class Solution {
public:
 bool isPossibleDivide(vector<int>& nums, int k) {
 map<int, int> mpp;
 for (int i = 0; i < nums.size(); i++) {
 mpp[nums[i]]++;
 }
 if (nums.size() % k != 0) return false;
 for (auto [first, second] : mpp) {
 if (second == 0)
 continue;
 while (second--) {
 for (int i = first; i < first + k; i++) {
 if (mpp[i] == 0) return false;
 mpp[i]--;
 }
 }
 }
 return true;
 }
};
