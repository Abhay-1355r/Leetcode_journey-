class Solution {
public:
    int longestMonotonicSubarray(vector<int>& nums) {
        int temp=1;
        int longest=1;
        int dec=1;
        for(int i=1;i<nums.size();i++){
            if(nums[i-1]<nums[i]){
                temp++;
                longest=max(longest,temp);
            }else temp=1;
            if(nums[i-1]>nums[i]){
                dec++;
                longest=max(longest,dec);
            }else dec=1;
        }
        return longest;
    }
};
