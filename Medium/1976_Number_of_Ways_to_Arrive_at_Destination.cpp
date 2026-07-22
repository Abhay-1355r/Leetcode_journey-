class Solution {
public:
    int countPaths(int n, vector<vector<int>>& roads) {
        vector<long long>ways(n,0);
        vector<long long>time_taken(n,LLONG_MAX);
        time_taken[0]=0;
        ways[0]=1;
        vector<vector<pair<long long,long long>>>adj(n);
        for(int i=0;i<roads.size();i++){
            adj[roads[i][0]].push_back({roads[i][1],roads[i][2]});
            adj[roads[i][1]].push_back({roads[i][0],roads[i][2]});
        }
        priority_queue<pair<long long,long long>,vector<pair<long long,long long>>,greater<pair<long long,long long>>>pq;
        pq.push({0,0});
        while(!pq.empty()){
            auto [time,node]=pq.top();
            pq.pop();
            if(time_taken[node]<time)continue;
            for(auto it : adj[node]){
                if(time_taken[it.first]>(long long)(time+it.second)){
                    time_taken[it.first]=time+it.second;
                    ways[it.first]=ways[node];
                    pq.push({time_taken[it.first],it.first});
                }else if(time_taken[it.first]==time+it.second){
                    ways[it.first]+=ways[node];
                    ways[it.first]%=1000000007;
                }
            }
        }
        return ways[n-1]%1000000007;
    }
};
