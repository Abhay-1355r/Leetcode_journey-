class Solution {
public:
    vector<vector<int>> floodFill(vector<vector<int>>& grid, int sr, int sc, int color) {
        int n=grid.size(),c2=0;
        int m=grid[0].size();
        queue<pair<int,int>>qu;
        int ans=0;
        qu.push({sr,sc});
        ans=grid[sr][sc];
        grid[sr][sc]=color;
        while(!qu.empty()){
            int r=qu.front().first;
            int c=qu.front().second;
            qu.pop();
            if(r-1>=0&&grid[r-1][c]==ans&&grid[r-1][c]!=color){grid[r-1][c]=color;qu.push({r-1,c});}
            if(r+1<n&&grid[r+1][c]==ans&&grid[r+1][c]!=color){grid[r+1][c]=color;qu.push({r+1,c});}
            if(c-1>=0&&grid[r][c-1]==ans&&grid[r][c-1]!=color){grid[r][c-1]=color;qu.push({r,c-1});}
            if(c+1<m&&grid[r][c+1]==ans&&grid[r][c+1]!=color){grid[r][c+1]=color;qu.push({r,c+1});}
        }
        return grid;
    }
};
