class DSU{
    vector<int>parent,size;
public:
    DSU (int n){
        parent.resize(n);
        size.resize(n);
        for(int i=0;i<n;i++){
            size[i]=1;
            parent[i]=i;
        }
    }
    int findparent(int i){
        if(parent[i]==i)return i;
        return parent[i]=findparent(parent[i]);
    }
    void findbysize(int u,int v){
        int parent_u=findparent(u);
        int parent_v=findparent(v);
        if(parent_u==parent_v)return;
        if(size[parent_u]<size[parent_v]){
            parent[parent_u]=parent_v;
            size[parent_v]+=size[parent_u];
        }else{
            parent[parent_v]=parent_u;
            size[parent_v]+=size[parent_u];
        }
    }
};
class Solution {
public:
    int removeStones(vector<vector<int>>& stones) {
        int maxrow=0;
        int maxcol=0;
        for(auto it :stones){
            maxrow=max(maxrow,it[0]);
            maxcol=max(maxcol,it[1]);
        }
        DSU ds(maxrow+maxcol+2);
        unordered_map<int,int>mpp;
        for(auto it:stones){
            int noderow=it[0];
            int nodecol=it[1]+maxrow+1;
            ds.findbysize(noderow,nodecol);
            mpp[noderow]=1;
            mpp[nodecol]=1;
        }
        int cnt=0;
        for(auto it:mpp){
            if(ds.findparent(it.first)==it.first)cnt++;
        }
        return stones.size()-cnt;
    }
};
