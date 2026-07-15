class Solution {
public:
    vector<int> eventualSafeNodes(vector<vector<int>>& graph) {
        int n=graph.size();
        vector<vector<int>>adj(n);
        vector<int>indegree(n,0);
        for(int i=0;i<n;i++){
            for(auto it : graph[i]){
                adj[it].push_back(i);
            }
        }
        for(int i=0;i<n;i++){
            for(auto it : adj[i]){
                indegree[it]++;
            }
        }
        queue<int>qu;
        for(int i=0;i<n;i++){
            if(indegree[i]==0)qu.push(i);
        }
        vector<int>ans;
        while(!qu.empty()){
            int node=qu.front();
            ans.push_back(node);
            qu.pop();
            for(auto it : adj[node]){
                indegree[it]--;
                if(indegree[it]==0)qu.push(it);
            }
        }
        sort(ans.begin(),ans.end());
        return ans;
    }
};
