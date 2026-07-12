class Solution {
public:
    bool canFinish(int n, vector<vector<int>>& edges) {
        vector<vector<int>>adj(n);
        for(int i=0;i<edges.size();i++){
            adj[edges[i][0]].push_back(edges[i][1]);
        }
        vector<int>indegree(n,0);
        for(int i=0;i<n;i++){
            for (auto it : adj[i]){
                indegree[it]++;
            }
        }
        queue<int>qu;
        int t=0 ;
        for(int i=0;i<n;i++){
            if(indegree[i]==0)qu.push(i);
        }
        while(!qu.empty()){
            int node=qu.front();
            qu.pop();
            t++;
            for(auto it : adj[node]){
                indegree[it]--;
                if(indegree[it]==0)qu.push(it);
            }
        }
        return n==t;
    }
    // bool dfs(int i, vector<bool>& visited, vector<bool>& inStack,
    //          vector<vector<int>>& v) {
    //     visited[i] = true;
    //     inStack[i] = true;
    //     for (auto it : v[i]) {
    //         if (!visited[it]) {
    //             if (dfs(it, visited, inStack, v)) {
    //                 return true;
    //             }
    //         } else if (inStack[it])
    //             return true;
    //     }
    //     inStack[i] = false;
    //     return false;
    // }
    // bool canFinish(int n, vector<vector<int>>& edges) {
    //     vector<bool> visited(n, false);
    //     vector<bool> inStack(n, false);
    //     vector<vector<int>> adj(n);
    //     for (auto e : edges) {
    //         adj[e[0]].push_back(e[1]);
    //     }
    //     for (int i = 0; i < n; i++) {
    //         if (visited[i] == false)
    //             if (dfs(i, visited, inStack, adj) == true)
    //                 return false;
    //     }
    //     return true;
    // }
};
