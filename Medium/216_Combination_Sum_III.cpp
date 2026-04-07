class Solution {
public:
 void fun(int i,vector<int>&arr,vector<vector<int>>&v,int target,vector<int>&temp,int k){
 if(target==0&&k==temp.size()){
 v.push_back(temp);
 return;
 }
 if(i>=arr.size()||target<0)return;
 temp.push_back(arr[i]);
 fun(i+1,arr,v,target-arr[i],temp,k);
 temp.pop_back();
 fun(i+1,arr,v,target,temp,k);
 return;
 }
 vector<vector<int>> combinationSum3(int k, int n) {
 vector<int>arr={1,2,3,4,5,6,7,8,9};
 vector<vector<int>>v;
 vector<int>temp;
 fun(0,arr,v,n,temp,k);
 return v;
 }
};
