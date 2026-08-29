class Solution {
public:
    int ans(int m, int n, vector<vector<int>>& dp,
            vector<vector<int>>& obstacleGrid) {
        if (m == 1 && n == 1)
            dp[m - 1][n - 1] = 1;
        if (m <= 0 || n <= 0)
            return 0;
        if (obstacleGrid[m - 1][n - 1] == 1)
            return dp[m - 1][n - 1] = 0;
        if (dp[m - 1][n - 1] != -1)
            return dp[m - 1][n - 1];
        return dp[m - 1][n - 1] = ans(m - 1, n, dp, obstacleGrid) +
                                  ans(m, n - 1, dp, obstacleGrid);
    }
    int uniquePathsWithObstacles(vector<vector<int>>& obstacleGrid) {
        int m = obstacleGrid.size();
        int n = obstacleGrid[0].size();
        vector<vector<int>> dp(m, vector<int>(n, -1));
        dp[0][0]=1;
        ans(m, n, dp, obstacleGrid);
        return dp[m - 1][n - 1];
    }
};
