class Solution {
public:
 int largestRectangleArea(vector<int>& arr) {
 int n=arr.size();
 stack<int>st;
 int maxarea=0;
 int pse;
 int nse;
 for(int i=0;i<n;i++){
 while(!st.empty()&&arr[st.top()]>arr[i]){
 int element=st.top();
 st.pop();
 nse=i;
 pse=st.empty()?-1:st.top();
 maxarea=max(arr[element]*(nse-pse-1),maxarea);
 }
 st.push(i);
 }
 while(!st.empty()){
 nse=n;
 int element=st.top();
 st.pop();
 pse=st.empty()?-1:st.top();
 maxarea=max(arr[element]*(nse-pse-1),maxarea);
 }
 return maxarea;
 }
};
