class Solution {
public:
    int rec(int a,int b,vector<vector<int>>&dp,vector<vector<int>>& grid){
        if(a<0||b<0)return 1e9;
        if(dp[a][b] != -1) return dp[a][b];
        if(a == 0 && b == 0){
           return dp[a][b] = grid[0][0] ; 
        }
        return dp[a][b] = min(rec(a-1,b,dp,grid),rec(a,b-1,dp,grid))+grid[a][b];
    }
public:
    int minPathSum(vector<vector<int>>& grid) {
        int m=grid.size();
        int n=grid[0].size();
        vector<vector<int>>dp(m,vector<int>(n,-1));
        return rec(m-1,n-1,dp,grid);
    }
};
