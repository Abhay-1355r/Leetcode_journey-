class Solution {
public:
    int numIslands(vector<vector<char>>& grid) {
        int m = grid.size();
        int n = grid[0].size();
        vector<vector<int>> visited(m, vector<int>(n, 0));
        int ans = 0;
        queue<pair<int, int>> qu;
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (grid[i][j] == '1' && visited[i][j] == 0) {
                    ans++;
                    qu.push({i, j});
                    visited[i][j] = 1;
                    while (!qu.empty()) {
                        int r = qu.front().first;
                        int c = qu.front().second;
                        qu.pop();
                        if (r - 1 >= 0 && grid[r - 1][c] == '1' &&
                            visited[r - 1][c] == 0)
                            {qu.push({r - 1, c});visited[r - 1][c] = 1;}
                        if (r + 1 < m && grid[r + 1][c] == '1' &&
                            visited[r + 1][c] == 0)
                            {qu.push({r + 1, c});visited[r + 1][c] = 1;}
                        if (c - 1 >= 0 && grid[r][c - 1] == '1' &&
                            visited[r][c - 1] == 0)
                            {qu.push({r, c - 1});visited[r][c - 1] = 1;}
                        if (c + 1 < n && grid[r][c + 1] == '1' &&
                            visited[r][c + 1] == 0)
                            {qu.push({r, c + 1});visited[r][c + 1] = 1;}
                    }
                }
            }
        }
        return ans;
    }
};
