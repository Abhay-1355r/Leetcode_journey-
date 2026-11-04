class Solution {
public:
    vector<int> getRow(long long rowIndex) {
        vector<long long>v(rowIndex+1);
        v[0]=1;
        v[rowIndex]=1;
        for(int i=1;i<=rowIndex-1;i++){
            if(v[i-1]%i==0){
                v[i]=(v[i-1]/i)*(rowIndex-i+1);
            }else if((rowIndex-i+1)%i==0){
                v[i]=((rowIndex-i+1)/i)*(v[i-1]);
            }else v[i]=((v[i-1])*(rowIndex-i+1))/i;
        }
        vector<int>V(rowIndex+1);
        for(int i=0;i<=rowIndex;i++){
            V[i]=v[i];
        }
        return V;
    }
};
