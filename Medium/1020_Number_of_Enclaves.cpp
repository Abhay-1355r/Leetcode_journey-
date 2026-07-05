class Solution {
public:
    int numEnclaves(vector<vector<int>>& board) {
        int m = board.size();
        int n = board[0].size();
        queue<pair<int, int>> qu;
        vector<vector<int>> visited(m, vector<int>(n, 0));
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (i == 0 || i == m - 1 || j == 0 || j == n - 1)
                    if(board[i][j] == 1) {
                    visited[i][j]=1;
                    qu.push({i, j});
                }
            }
        }
        while (!qu.empty()) {
            int r = qu.front().first;
            int c = qu.front().second;
            qu.pop();
            if (r - 1 >= 0 && board[r - 1][c] == 1 && !visited[r - 1][c]) {
                visited[r-1][c] = 1;
                qu.push({r - 1, c});
            }
            if (r + 1 < m && board[r + 1][c] == 1 && !visited[r + 1][c]) {
                visited[r+1][c] = 1;
                qu.push({r + 1, c});
            }
            if (c - 1 >= 0 && board[r][c - 1] == 1 && !visited[r][c - 1]) {
                visited[r][c-1] = 1;
                qu.push({r, c - 1});
            }
            if (c + 1 < n && board[r][c + 1] == 1 && !visited[r][c + 1]) {
                visited[r][c+1] = 1;
                qu.push({r, c + 1});
            }
        }
        int ans=0;
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                if (visited[i][j] == 0 && board[i][j]==1) {
                    ans++;  
                }
            }
        }
        return ans;
    }
};
