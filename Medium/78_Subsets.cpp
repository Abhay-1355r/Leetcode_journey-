class Solution {
public:
 void f(int index,vector<vector<int> >& ds,int n,vector<int>& nums,vector<int>& arr){
 if(index>=n){
 ds.push_back(arr);
 return;
 }
 arr.push_back(nums[index]);
 f(index+1,ds,n,nums,arr);
 arr.pop_back();
 f(index+1,ds,n,nums,arr);
 }
 vector<vector<int> > subsets(vector<int>& nums) {
 vector<vector<int>>ds;
 vector<int>arr;
 int n= nums.size();
 f(0,ds,n,nums,arr);
 return ds; 
 }
};
