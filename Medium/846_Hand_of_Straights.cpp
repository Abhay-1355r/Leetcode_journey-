class Solution {
public:
 bool isNStraightHand(vector<int>& nums, int k) {
 if (nums.size() % k != 0) return false;
 map<int, int> mpp;
 for (int i = 0; i < nums.size(); i++) {
 mpp[nums[i]]++;
 }
 for (auto [first, second] : mpp) {
 if (second > 0) {
 for (int i = first; i < first + k; i++) {
 if (mpp[i] < second) return false;
 mpp[i] -= second;
 }
 }
 }
 return true;
 }
};
