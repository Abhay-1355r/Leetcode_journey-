class Solution {
public:
    int rob(vector<int>& nums) {
        int n=nums.size();
        if(n==1)return nums[0];
        if(n==2)return max(nums[0],nums[1]);
        if(n==3)return max({nums[0],nums[1],nums[2]});
        vector<int>nums1(n-1);
        vector<int>nums2(n-1);
        for(int i=0;i<n-1;i++){
            nums1[i]=nums[i];
            nums2[i]=nums[i+1];
        }
        vector<int>dp1(n);
        vector<int>dp2(n);
        dp1[0]=nums[0];
        dp1[1]=nums[1];
        dp2[0]=nums[1];
        dp2[1]=nums[2];
        for(int i=2;i<n-1;i++){
            if(i==2){
                dp1[i]=dp1[0]+nums1[2];
                dp2[i]=dp2[0]+nums2[2];
            } else {
                dp1[i]=max(dp1[i-2],dp1[i-3])+nums1[i];
                dp2[i]=max(dp2[i-2],dp2[i-3])+nums2[i];
            }
        }
        return max({dp1[n-2],dp2[n-3],dp1[n-3],dp2[n-2]});
    }
};
