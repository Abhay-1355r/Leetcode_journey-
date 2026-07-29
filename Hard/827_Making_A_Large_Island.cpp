class DSU{
public:
    vector<int>parent,size;
    DSU(int n){
        size.resize(n);
        parent.resize(n);
        for(int i=0;i<n;i++){
            parent[i]=i;
            size[i]=1;
        }
    }
    int findparent(int i){
        if(parent[i]==i)return i;
        return parent[i]=findparent(parent[i]);
    }
    void unionbysize(int u,int v){
        int p_u=findparent(u);
        int p_v=findparent(v);
        if(p_u==p_v)return;
        if(size[p_u]<size[p_v]){
            parent[p_u]=p_v;
            size[p_v]+=size[p_u];
        }else{
            parent[p_v]=p_u;
            size[p_u]+=size[p_v];
        }

    }
};
class Solution {
private:
    bool valid(int a,int b,int n,int m){
        return a>=0&&b>=0&&a<n&&b<m;
    }
public:
    int largestIsland(vector<vector<int>>& grid) {
        int n=grid.size();
        int m=grid[0].size();
        DSU ds(n*m);
        vector<vector<int>> visited(n, vector<int>(m, 0));
        vector<pair<int,int>>operators;
        set<int> unique_parents;
        int ans=0;
        int cnt=0;
        int haszero=0;
        for(int i=0;i<n;i++){
            for(int j=0;j<m;j++){
                if(grid[i][j]==1){
                    operators.push_back({i,j});
                }else haszero=1;
            }
        }
        for(auto it:operators){
            int row=it.first;
            int col=it.second;
            if((visited[row][col])==1){
                continue;
            }
            visited[row][col]=1;
            cnt++;
            int rows[]={-1,0,1,0};
            int column[]={0,-1,0,1};
            for(int i=0;i<4;i++){
                int adj_row=row+rows[i];
                int adj_col=col+column[i];
                if (valid(adj_row,adj_col,n,m)){
                    if(visited[adj_row][adj_col]==1){
                        int nodeno=row*m+col;
                        int adjnodeno=adj_row*m+adj_col;
                        if(ds.findparent(nodeno)!=ds.findparent(adjnodeno)){
                            cnt--;
                            ds.unionbysize(nodeno,adjnodeno);
                        }
                    }
                }
                
            }
        }
        for(int i=0;i<n;i++){
            for(int j=0;j<m;j++){
                if(grid[i][j]==1){
                    continue;
                }
                unique_parents.clear();
                int temp=0;
                int rows[]={-1,0,1,0};
                int column[]={0,-1,0,1};
                for(int k=0;k<4;k++){
                    int adj_row=i+rows[k];
                    int adj_col=j+column[k];
                    if(valid(adj_row, adj_col, n, m) && grid[adj_row][adj_col] == 1){
                        unique_parents.insert(ds.findparent(adj_row*m+adj_col));
                    }
                }
                for(auto parent : unique_parents){
                    temp += ds.size[parent];
                }
                ans=max(ans,temp+1);
            }
        }
        if(!haszero)return m*n;
        return ans;
    }
};
