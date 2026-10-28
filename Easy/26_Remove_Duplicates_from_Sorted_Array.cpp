class Solution {
public:
    int removeDuplicates(vector<int>& nums) {
        int a=0,b=1;
        int n=nums.size();
        int counter=0;
        // for(int i=1;i<n;i++){
        //     if(v[i]==v[i-1])counter++;
        // }
        // if(counter==0)return n;
        while(b < n){
            while(b<n&&nums[a]>=nums[b])b++;
            if(b < n && nums[a] != nums[b]){
                a++;
                swap(nums[a],nums[b]);
                counter++;
            }
        }
        return counter+1;
    }
};
