class Solution {
public:
 // vector<int> topKFrequent(vector<int>& nums, int k) {
 // set<int>st;
 // unordered_map<int,int>mpp;
 // priority_queue<int,vector<int>,greater<int>>pq;
 // vector<pair<int,int>>vp;
 // vector<int>ans;
 // int n=nums.size();
 // for(int i=0;i<nums.size();i++){
 // st.insert(nums[i]);
 // mpp[nums[i]]++;
 // }
 // for(auto it:st){
 // vp.push_back({mpp[it],it});
 // }
 // sort(vp.rbegin(),vp.rend());
 
 // for(int i=0;i<k;i++){
 // ans.push_back(vp[i].second);
 // }
 // return ans;
 // }
 static bool cmp(pair<int, int>& a, pair<int, int>& b){
 return a.first > b.first;
 }
 vector<int> topKFrequent(vector<int>& nums, int k) {
 unordered_map<int,int>mpp;
 vector<pair<int,int>>vp;
 vector<int>ans;
 int n=nums.size();
 for(int i=0;i<nums.size();i++){
 mpp[nums[i]]++;
 }
 for(auto it:mpp){
 vp.push_back({it.second,it.first});
 }
 nth_element(vp.begin(),vp.begin()+k-1,vp.end(),cmp);
 for(int i=0;i<k;i++){
 ans.push_back(vp[i].second);
 }
 return ans;
 }
};
