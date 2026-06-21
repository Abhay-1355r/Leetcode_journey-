class Solution {
public:
 int jump(vector<int>& nums) {
 int poss=0;
 int ans=0;
 for(int i=0;i<nums.size();i++){
 if(poss<nums[i])poss=nums[i];
 nums[i]=max(poss,nums[i]);
 poss--;
 }
 poss=0;
 for(int i=0;i<nums.size();i++){
 if(poss==0&&i<nums.size()-1){
 ans++;
 poss=nums[i];
 } 
 poss--;
 }
 return ans;
 }
};
