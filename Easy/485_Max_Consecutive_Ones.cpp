class Solution {
public:
    int findMaxConsecutiveOnes(vector<int>& nums) {
        int ans=0;
        int counter=0;
        for(auto it : nums){
            if(it==1)counter++;
            ans=max(counter,ans);
            if(it==0)counter=0;
        }
        return ans;
    }
};
