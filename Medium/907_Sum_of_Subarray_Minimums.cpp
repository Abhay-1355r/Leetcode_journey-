class Solution {
private:
 vector<int>findnse(vector<int>&arr){
 int n=arr.size();
 vector<int> nse(n);
 stack<int>st;
 for(int i=n-1;i>=0;i--){
 while(!st.empty()&&arr[st.top()]>=arr[i])st.pop();
 nse[i]=st.empty()?n:st.top();
 st.push(i);
 }
 return nse;
 }
 vector<int>findpse(vector<int>&arr){
 int n=arr.size();
 vector<int> pse(n);
 stack<int>st;
 for(int i=0;i<n;i++){
 while(!st.empty()&&arr[st.top()]>arr[i])st.pop();
 pse[i]=st.empty()?-1:st.top();
 st.push(i);
 }
 return pse;
 }
public:
 int sumSubarrayMins(vector<int>& arr) {
 int total=0;
 int n= arr.size();
 int mod=1e9+7;
 vector<int>nse=findnse(arr);
 vector<int>pse=findpse(arr);
 for(int i=0;i<n;i++){
 int right = i-nse[i];
 int left= pse[i]-i;
 total = (total+(left*right*1ll*arr[i])%mod)%mod;
 }
 return total;
 }
};
