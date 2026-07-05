class Solution {
public:
    int orangesRotting(vector<vector<int>>& grid) {
        int n=grid.size(),c2=0;
        int m=grid[0].size();
        queue<pair<pair<int,int>,int>>qu;
        int cnt=0;
        for(int i=0;i<n;i++){
            for(int j=0;j<m;j++){
                if(grid[i][j]==2){qu.push({{i,j},0});cnt++;}
            }
        }
        int ans=0;
        while(!qu.empty()){
            int r=qu.front().first.first;
            int c=qu.front().first.second;
            int time=qu.front().second;
            ans=max(ans,time);
            qu.pop();
            if(r-1>=0&&grid[r-1][c]==1){grid[r-1][c]=2;qu.push({{r-1,c},time+1});}
            if(r+1<n&&grid[r+1][c]==1){grid[r+1][c]=2;qu.push({{r+1,c},time+1});}
            if(c-1>=0&&grid[r][c-1]==1){grid[r][c-1]=2;qu.push({{r,c-1},time+1});}
            if(c+1<m&&grid[r][c+1]==1){grid[r][c+1]=2;qu.push({{r,c+1},time+1});}
        }
        for(int i=0;i<n;i++){
            for(int j=0;j<m;j++){
                if(grid[i][j]==1)return -1;
            }
        }
        return ans;
    }
};
