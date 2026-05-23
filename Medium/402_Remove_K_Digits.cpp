class Solution {
public:
 string removeKdigits(string nums, int k) {
 stack<char> st;
 int i = 0;
 int n=k;
 if (k == nums.size())
 return "0";
 while (k && i < nums.size()) {
 if (st.empty()) {
 st.push(nums[i++]);
 } else if (st.top() < nums[i]) {
 st.push(nums[i++]);
 } else{
 while(!st.empty()&&k>0&&st.top()>nums[i]){
 st.pop();
 k--;
 }
 st.push(nums[i++]);
 }
 }
 if (i < nums.size()) {
 while (i < nums.size()) {
 st.push(nums[i++]);
 }
 }
 string s = "";
 while (!st.empty()) {
 s +=st.top();
 st.pop();
 }
 reverse(s.begin(), s.end());
 // if the no. is increasing so removing from the last
 if (s.size() > nums.size() - n) {
 s.erase(s.size() - k, k);
 }
 int count=s.size();
 for (int i = 0; i < s.size(); i++) {
 if (s[i] != '0') {
 count = i;
 break;
 }
 }
 
 s.erase(0, count);
 if(s.size()==0)return "0";
 return s;
 }
};
