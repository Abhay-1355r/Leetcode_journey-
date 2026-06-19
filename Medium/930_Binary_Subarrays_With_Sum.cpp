class Solution {
 int sumt(vector<int>nums,int goal){
 if (goal < 0) return 0;
 int n=nums.size();
 int l=0,r=0,ans=0,sum=0;
 while(r<n){
 sum+=nums[r];
 while(l<n&&sum>goal){
 sum-=nums[l];
 l++;
 }
 ans+=r-l+1;
 r++;
 }
 return ans;
 }
public:
 int numSubarraysWithSum(vector<int>& nums, int goal) {
 return sumt(nums,goal)-sumt(nums,goal-1);
 }
};
