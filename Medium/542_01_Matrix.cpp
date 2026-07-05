class Solution {
public:
    vector<vector<int>> updateMatrix(vector<vector<int>>& mat) {
        int n=mat.size();
        int m=mat[0].size();
        int visited[n][m];
        queue<pair<pair<int,int>,int>>qu;
        for(int i=0;i<n;i++){
            for (int j=0;j<m;j++){
                visited[i][j]=0;
                if(mat[i][j]==0){
                    qu.push({{i,j},0});
                    visited[i][j]=1;
                }
            }
        }
        while(!qu.empty()){
            int r=qu.front().first.first;
            int c=qu.front().first.second;
            int dist=qu.front().second;
            mat[r][c]=dist;
            qu.pop();
            if(r-1>=0&&!visited[r-1][c]){qu.push({{r-1,c},dist+1});visited[r-1][c]=1;}
            if(r+1<n&&!visited[r+1][c]){qu.push({{r+1,c},dist+1});visited[r+1][c]=1;}
            if(c-1>=0&&!visited[r][c-1]){qu.push({{r,c-1},dist+1});visited[r][c-1]=1;}
            if(c+1<m&&!visited[r][c+1]){qu.push({{r,c+1},dist+1});visited[r][c+1]=1;}
        }
        return mat;
    }
};
