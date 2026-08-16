class Solution {
// private:
//     int recurence(int n){
//         if(n==0)return 1;
//         if(n==1)return 1;
//         return recurence(n-1)+recurence(n-2);
//     }
public:
    int climbStairs(int n) {
        vector<int>dp(n+1,0);
        dp[0]=1;
        dp[1]=2;
        if(n==2||n==1)return n;
        for(int i=2;i<n;i++){
            dp[i]=dp[i-1]+dp[i-2];
        }
        return dp[n-1];
    }
};
