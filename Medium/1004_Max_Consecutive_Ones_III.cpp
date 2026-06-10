class Solution {
public:
 int longestOnes(vector<int>& nums, int k) {
 int n=nums.size();
 int a=0,j=1,cnt0=0;
 int ans=0,sum=0;
 for(int i=0;i<n;i++)if(nums[i]==0)cnt0++;
 if(k>=cnt0)return n;
 int i=0;
 while(i<n&&sum<k){
 if(nums[i]==0)sum++;
 i++;
 }
 while(i<n&&nums[i]==1)i++;
 j=0;ans=i-j;
 while(i<n){
 if(j<n&&nums[j]==0)j++;
 else{
 while(j<n&&nums[j]!=0)j++;
 j++;
 }
 i++;
 while(i<n&&nums[i]==1)i++;
 ans=max(ans,i-j);
 }
 return ans;
 }
};
