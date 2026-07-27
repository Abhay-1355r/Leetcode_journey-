class Solution {
public:
    int maxProduct(vector<int>& nums) {
        int first_max=nums[0];
        int ans=0;
        for(int i=1;i<nums.size();i++){
            ans=max(ans,(first_max-1)*(nums[i]-1));
            if(nums[i]>=first_max)first_max=nums[i];
        }
        return ans;
    }
};
