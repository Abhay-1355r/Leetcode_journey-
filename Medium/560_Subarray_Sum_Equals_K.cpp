class Solution {
public:
 int subarraySum(vector<int>& nums, int k) {
 int n=nums.size();
 int ans=0,psum=0;
 map<int,int>mpp;
 mpp[0]++;
 for(int i=0;i<n;i++){
 psum+=nums[i];
 ans+=(mpp[psum-k]);
 mpp[psum]++;
 }
 return ans;
 }
};
