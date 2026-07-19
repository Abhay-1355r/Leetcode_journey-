class Solution {
public:
    int shortestPathBinaryMatrix(vector<vector<int>>& grid) {
        int n=grid.size();
        vector<vector<int>>v(grid.size(),vector<int>(grid.size(),INT_MAX));
        if(grid[0][0]==1||grid[n-1][n-1]==1)return -1;
        v[0][0]=1;
        queue<pair<pair<int,int>,int>>qu;
        qu.push({{0,0},1});
        vector<vector<int>>visited(n,vector<int>(n,0));
        while(!qu.empty()){
            auto [xy,z]=qu.front();
            auto [x,y]=xy;
            v[x][y]=min(z,v[x][y]);
            qu.pop();
            if(grid[x][y]==0){
                if(x-1>=0&&y-1>=0&&x-1<n&&y-1<n&&(!visited[x-1][y-1])){
                    if(grid[x-1][y-1]==0)qu.push({{x-1,y-1},z+1});
                    visited[x-1][y-1]=1;
                }
                if(x>=0&&y-1>=0&&x<n&&y-1<n&&(!visited[x][y-1])){
                    if(grid[x][y-1]==0)qu.push({{x,y-1},z+1});
                    visited[x][y-1]=1;
                }
                if(x+1>=0&&y-1>=0&&x+1<n&&y-1<n&&(!visited[x+1][y-1])){
                    if(grid[x+1][y-1]==0)qu.push({{x+1,y-1},z+1});
                    visited[x+1][y-1]=1;
                }
                if(x-1>=0&&y>=0&&x-1<n&&y<n&&(!visited[x-1][y])){
                    if(grid[x-1][y]==0)qu.push({{x-1,y},z+1});
                    visited[x-1][y]=1;
                }
                if(x+1>=0&&y>=0&&x+1<n&&y<n&&(!visited[x+1][y])){
                    if(grid[x+1][y]==0)qu.push({{x+1,y},z+1});
                    visited[x+1][y]=1;
                }
                if(x-1>=0&&y+1>=0&&x-1<n&&y+1<n&&(!visited[x-1][y+1])){
                    if(grid[x-1][y+1]==0)qu.push({{x-1,y+1},z+1});
                    visited[x-1][y+1]=1;
                }
                if(x>=0&&y+1>=0&&x<n&&y+1<n&&(!visited[x][y+1])){
                    if(grid[x][y+1]==0)qu.push({{x,y+1},z+1});
                    visited[x][y+1]=1;
                }
                if(x+1>=0&&y+1>=0&&x+1<n&&y+1<n&&(!visited[x+1][y+1])){
                    if(grid[x+1][y+1]==0)qu.push({{x+1,y+1},z+1});
                    visited[x+1][y+1]=1;
                }
            }
        }
        if(v[n-1][n-1]==INT_MAX)return -1;
        return v[n-1][n-1];
    }
};
