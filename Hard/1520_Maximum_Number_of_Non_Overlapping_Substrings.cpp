class Solution {
    void dfs(int node, vector<int>& vis, vector<vector<int>>& graph, 
    stack<int>& st) {
        vis[node]=1;
        for (int v : graph[node]) {
            if (!vis[v]) dfs(v, vis, graph, st);
        }
        st.push(node);
    }
    void dfs2(int node, vector<vector<int>>& transpose, vector<int>& vis2,
    vector<int>& temp) {
        vis2[node] = 1;
        temp.push_back(node);
        for (int v : transpose[node]) {
            if (!vis2[v]) dfs2(v, transpose, vis2, temp);
        }
    }
public:
    vector<string> maxNumOfSubstrings(string s) {
        vector<int>vis(26,0),vis2(26,0),first(26,-1),last(26,-1),
        scc_index(26,-1);
        for(int i=0;i<s.size();i++){
            if(first[s[i]-'a']==-1)first[s[i]-'a']=i;
            last[s[i]-'a']=i;
        }
        vector<vector<int>>graph(26);
        for(int i=0;i<26;i++){
            if(first[i]!=-1){
                for(int j=first[i];j<=last[i];j++){
                    if((int)(s[j]-'a')!=i)graph[i].push_back((int)(s[j]-'a'));
                }
            }
        }
        stack<int>st;
        for(int i=0;i<26;i++){
            if(first[i]!=-1&&!vis[i])dfs(i,vis,graph,st);
        }
        vector<vector<int>>transpose(26);
        for(int i=0;i<26;i++){
            for(auto it:graph[i]){
                transpose[it].push_back(i);
            }
        }
        vector<vector<int>> scc;
        while(!st.empty()){
            int node=st.top();
            st.pop();
            if(!vis2[node]){
                vector<int> temp;
                dfs2(node,transpose,vis2,temp);
                scc.push_back(temp);
            }
        }
        for(int i=0;i<scc.size();i++){
            for(auto it:scc[i]){
                scc_index[it]=i;
            }
        }
        vector<int> outdegree(scc.size(),0);
        for(int u=0;u<26;u++){
            if(first[u]!=-1)for(auto v:graph[u]){
                if(scc_index[u]!=scc_index[v])outdegree[scc_index[u]]++;
            }
        }
        vector<string>result;
        for(int i=0;i<scc.size();i++){
            if(outdegree[i]==0){
                int l=s.size(),r=-1;
                for(auto node:scc[i]){
                    l=min(l,first[node]);
                    r=max(r,last[node]);
                }
                if(l!=s.size()&&r!=-1) {
                    string substr=s.substr(l,r-l+1);
                    if(!substr.empty())result.push_back(substr);
                }
            }
        }
        return result;
    }
};
