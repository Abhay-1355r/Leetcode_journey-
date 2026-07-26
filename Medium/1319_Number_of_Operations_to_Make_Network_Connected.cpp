class DSU{
public:
    vector<int>parent,size;
    DSU(int n){
        parent.resize(n);
        size.resize(n);
        for(int i=0;i<n;i++)parent[i]=i;
    }
    int findparent(int n){
        if(parent[n]==n)return n;
        return parent[n]=findparent(parent[n]);
    }
    void unionbysize(int u,int v){
        int pv=findparent(v);
        int pu=findparent(u);
        if(pv==pu)return;
        if(size[pu]<size[pv]){
            parent[pu]=pv;
            size[pv]+=size[pu];
        }else{
            parent[pv]=pu;
            size[pu]+=size[pv];
        }
    }
};
class Solution {
public:
    int makeConnected(int n, vector<vector<int>>& connections) {
        if(connections.size()<n-1)return -1;
        DSU ds(n);
        int extra = 0;
        for(auto it : connections){
            int u=it[0];
            int v=it[1];
            if(ds.findparent(u)==ds.findparent(v))extra++;
            else ds.unionbysize(u,v);
        }
        int components=0;
        for(int i=0;i<n;i++){
            if(ds.findparent(i)==i)components++;
        }
        return components-1;
    }
};
