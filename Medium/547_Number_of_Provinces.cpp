class Solution {
public:
int ans=0;
    void dfs(int i,vector<int>&visited,vector<vector<int>>&v){
        for(auto it:v[i]){
            if(visited[it]==0){
                visited[it]=1;
                dfs(it,visited,v);
            }
        }
    }
public:
    int findCircleNum(vector<vector<int>>& isConnected) {
        int n=isConnected.size();
        vector<vector<int>>v(n);
        for(int i=0;i<n;i++){
            for(int j=0;j<n;j++){
                if(i!=j&&isConnected[i][j]==1){
                    v[i].push_back(j);
                }
            }
        }
        vector<int>visited(n,0);
        for(int i=0;i<n;i++){
            if(visited[i]==0)ans++;
            for(auto it:v[i]){
                if(visited[it]==0){
                    dfs(it,visited,v);
                }
            }
        }
        return ans;
    }
};
