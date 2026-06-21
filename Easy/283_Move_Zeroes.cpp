class Solution {
public:
 void moveZeroes(vector<int>& nums) {
 int n=nums.size();
 int l=0,r=1;
 while(r<n){
 if(nums[l]==0&&nums[r]==0){
 r++;
 continue;
 }
 if(nums[l]==0&&nums[r]!=0){
 swap(nums[l],nums[r]);
 l++;
 r++;
 continue;
 }
 if(nums[l]!=0&&nums[r]==0){
 l++;
 r++;
 continue;
 }
 if(nums[l]!=0&&nums[r]!=0){
 l++;
 r++;
 continue;
 }
 }
 }
};
