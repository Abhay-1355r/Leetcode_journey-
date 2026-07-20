class Solution {
public:
    int findCheapestPrice(int n, vector<vector<int>>& flights, int src, int dst, int k) {
        vector<vector<pair<int,int>>>v(n);
        for(int i=0;i<flights.size();i++){
            v[flights[i][0]].push_back({flights[i][1],flights[i][2]});
        }
        int total_cost=0;
        vector<int>cost(n,INT_MAX);
        cost[src]=0;
        queue<pair<pair<int,int>,int>>pq;
        pq.push({{0,src},0});
        while(!pq.empty()){
            auto [weightcurr_parent,level]=pq.front();
            auto [weight,curr_parent]=weightcurr_parent;
            pq.pop();
            if(level>k)continue;
            for(auto it :v[curr_parent]){
                if(cost[it.first]>weight+it.second){
                    cost[it.first]=min(weight+it.second,cost[it.first]);
                    pq.push({{weight+it.second,it.first},level+1});
                }
            }
        }
        if(cost[dst]==INT_MAX)return -1;
        return cost[dst];
    }
};
