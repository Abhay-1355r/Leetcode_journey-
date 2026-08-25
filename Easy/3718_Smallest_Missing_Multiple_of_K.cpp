class Solution {
public:
    int missingMultiple(vector<int>& nums, int k) {
        unordered_map<int,int>mpp;
        for(auto &it: nums){
            mpp[it]=1;
        }
        int temp=k;
        while(mpp[temp]==1)temp+=k;
        return temp;
    }
};
