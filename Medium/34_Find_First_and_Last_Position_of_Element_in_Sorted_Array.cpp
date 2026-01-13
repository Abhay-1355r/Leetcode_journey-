class Solution {
public:
 vector<int> searchRange(vector<int>& nums, int target) {
 int n=nums.size();
 vector<int>a(2,-1);
 int low=0,high=n-1;
 int lb=-1,hb=-1;
 if(n==0) return a;
 while(low<=high){
 int mid=(low +high)/2;
 if(nums[mid]==target){
 lb=mid;high=mid-1;
 } else if(nums[mid]>target){
 high=mid-1;
 } else low=mid+1;
 }
 low=0;high=n-1;
 if (lb==-1) return a;
 while(low<=high){
 int mid=(low+high)/2;
 if(nums[mid]==target){
 hb=mid;low=mid+1;
 } else if(nums[mid]>target){
 high=mid-1;
 } else low=mid+1;
 }
 if(lb<=n-1){
 a[0]=lb;a[1]=hb;
 return a;
 } 
 return a;
 }
};
