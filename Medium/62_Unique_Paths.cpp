class Solution {
public:
    int rec(int a,int b,vector<vector<int>>&dp){
        if(a<0||b<0)return 0;
        if(dp[a][b] != -1) return dp[a][b];
        if(a == 1 && b == 1){
           return dp[a][b] = 1 ; 
        } else {
        return dp[a][b] = rec(a-1,b,dp) + rec(a,b-1,dp);
        }
        return 0;
    }
public:
    int uniquePaths(int m, int n) {
        vector<vector<int>>dp(m+1,vector<int>(n+1,-1));
        dp[1][1]=1;
        return rec(m,n,dp);
    }
};
