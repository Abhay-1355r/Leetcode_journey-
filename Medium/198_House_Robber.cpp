class Solution {
public:
    int rob(vector<int>& nums) {
        int n=nums.size();
        vector<int>dp(n);
        dp[0]=nums[0];
        if(n==1)return dp[n-1];
        if(n>0)dp[1]=nums[1];
        int two_jump=INT_MIN;
        for(int i=2;i<n;i++){
            int one_jump=dp[i-2]+nums[i];
            if(i>2){
                two_jump=dp[i-3]+nums[i];
            }
            dp[i]=max(one_jump,two_jump);
        }
        return max(dp[n-1],dp[n-2]);
    }
};
