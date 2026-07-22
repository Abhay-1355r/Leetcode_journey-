class Solution {
public:
    int networkDelayTime(vector<vector<int>>& times, int n, int k) {
        vector<vector<pair<int,int>>>adj(n+1);
        for(int i=0;i<times.size();i++){
            adj[times[i][0]].push_back({times[i][1],times[i][2]});
        }
        priority_queue<pair<int,int>,vector<pair<int,int>>,greater<pair<int,int>>>pq;
        pq.push({0,k});
        
        vector<int>weight(n+1,INT_MAX);
        weight[k]=0;
        while(!pq.empty()){
            auto [curr_weight,node]=pq.top();
            pq.pop();
            if(weight[node]<curr_weight)continue;
            for(auto it : adj[node]){
                if(weight[it.first]>curr_weight+it.second){
                    weight[it.first]=curr_weight+it.second;
                    pq.push({curr_weight+it.second,it.first});
                }
            }
        }
        int ans=0;
        for(int i=1;i<=n;i++)ans=max(ans,weight[i]) ;
        if(ans==INT_MAX)return -1;
        return ans;
    }
};
