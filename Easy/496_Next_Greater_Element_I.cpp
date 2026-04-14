class Solution {
public:
 vector<int> nextGreaterElement(vector<int>& nums1, vector<int>& nums2) {
 int n=nums2.size();
 vector<int>ans(n);
 vector<int>ans1;
 stack<int>st;
 for(int i=n-1;i>=0;i--){
 if(st.empty()&&i>=0){
 ans[i]=-1;
 st.push(nums2[i]);
 }else{
 while(st.size()>0&&st.top()<nums2[i]){
 st.pop();
 }
 if(!st.empty())ans[i]=st.top();
 else ans[i]=-1;
 if(st.empty())ans[i]=-1;
 st.push(nums2[i]);
 }
 }
 for(int i=0;i<nums1.size();i++){
 for(int j=0;j<n;j++){
 if(nums1[i]==nums2[j])ans1.push_back(ans[j]);
 }
 }
 return ans1;
 }
};
