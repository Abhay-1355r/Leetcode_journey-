class Solution {
public:
    int minimumEffortPath(vector<vector<int>>& heights) {
        int n=heights.size();
        int m=heights[0].size();
        priority_queue<pair<int,pair<int,int>>,vector<pair<int,pair<int,int>>>,greater<pair<int,pair<int,int>>>>pq;
        vector<vector<int>>v(n,vector<int>(m,INT_MAX));
        v[0][0]=0;
        pq.push({0,{0,0}});
        while(!pq.empty()){
            auto[diff,xy]=pq.top();
            auto [x,y]=xy;
            pq.pop();
            if(x==n-1&&y==m-1)return diff;
            if(diff>v[x][y])continue;
            if(x-1>=0){
                int next_diff=max(diff,abs(heights[x-1][y]-heights[x][y]));
                if(next_diff<v[x-1][y]){
                    v[x-1][y]=next_diff;
                    pq.push({next_diff,{x-1,y}});
                }
            }
            if(x+1<n){
                int next_diff=max(diff,abs(heights[x+1][y]-heights[x][y]));
                if(next_diff<v[x+1][y]){
                    v[x+1][y]=next_diff;
                    pq.push({next_diff,{x+1,y}});
                }
            }
            if(y-1>=0){
                int next_diff=max(diff,abs(heights[x][y-1]-heights[x][y]));
                if(next_diff<v[x][y-1]){
                    v[x][y-1]=next_diff;
                    pq.push({next_diff,{x,y-1}});
                }
            }
            if(y+1<m){
                int next_diff=max(diff,abs(heights[x][y+1]-heights[x][y]));
                if(next_diff<v[x][y+1]){
                    v[x][y+1]=next_diff;
                    pq.push({next_diff,{x,y+1}});
                }
            }
        }
        return 0;
    }
};
