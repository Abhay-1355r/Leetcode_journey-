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
public:
    vector<vector<string>> accountsMerge(vector<vector<string>>& accounts) {
        unordered_map<string ,int>mpp;
        int n= accounts.size();
        DSU ds(n);
        for(int i=0;i<n;i++){
            for(int j=1;j<accounts[i].size();j++){
                if(mpp.find(accounts[i][j])==mpp.end()){
                    mpp[accounts[i][j]]=i;
                }else{
                    ds.unionbysize(i,mpp[accounts[i][j]]);
                }
            }
        }

        vector<vector<string>>merged(n);
        for(auto it:mpp){
            int node=ds.findparent(it.second);
            merged[node].push_back(it.first);
        }
        vector<vector<string>>ans;
        for(int i=0;i<n;i++){
            if(merged[i].size()==0)continue;
            sort(merged[i].begin(),merged[i].end());
            vector<string>temp;
            temp.push_back(accounts[i][0]);

            for(auto it: merged[i])temp.push_back(it);
            ans.push_back(temp);
        }
        return ans;
    }
};
