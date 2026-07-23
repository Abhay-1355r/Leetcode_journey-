class Solution {
public:
    int findTheCity(int n, vector<vector<int>>& edges, int distanceThreshold) {
        vector<vector<int>>distance(n,vector<int>(n,1e9));

        for(int i=0;i<edges.size();i++){
            distance[edges[i][0]][edges[i][1]]=edges[i][2];
            distance[edges[i][1]][edges[i][0]]=edges[i][2];
        }

        for(int i=0;i<n;i++)distance[i][i]=0;

        for(int i=0;i<n;i++){
            for(int j=0;j<n;j++){
                for(int k=0;k<n;k++){
                    if(distance[j][i]!=1e9&&distance[i][k]!=1e9){
                        distance[j][k]=min(distance[j][k],distance[j][i]+distance[i][k]);
                    }
                }
            }
        }
        int prev_count=n,prev_city=-1;
        for(int i=0;i<n;i++){
            int count=0;
            for(int j=0;j<n;j++){
                if(distance[i][j]<=distanceThreshold)count++;
            }
            if(count<=prev_count){
                prev_count=count;
                prev_city=i;
            }
        }
        return prev_city;
    }
};
