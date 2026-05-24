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
 vector<int>findnge(vector<int>&arr){
 int n=arr.size();
 vector<int> nge(n);
 stack<int>st;
 for(int i=n-1;i>=0;i--){
 while(!st.empty()&&arr[st.top()]<=arr[i])st.pop();
 nge[i]=st.empty()?n:st.top();
 st.push(i);
 }
 return nge;
 }
 vector<int>findpge(vector<int>&arr){
 int n=arr.size();
 vector<int> pge(n);
 stack<int>st;
 for(int i=0;i<n;i++){
 while(!st.empty()&&arr[st.top()]<arr[i])st.pop();
 pge[i]=st.empty()?-1:st.top();
 st.push(i);
 }
 return pge;
 }
public:
 long long subArrayRanges(vector<int>& arr) {
 long long total1=0,total2=0;
 long long n= arr.size();
 long long mod=1e18;
 vector<int>nse=findnse(arr);
 vector<int>pse=findpse(arr);
 vector<int>pge=findpge(arr);
 vector<int>nge=findnge(arr);
 for(int i=0;i<n;i++){
 int right = i-pse[i];
 int left= nse[i]-i;
 total1 = (total1+(left*right*1ll*arr[i])%mod)%mod;
 }
 for(int i=0;i<n;i++){
 int right = i-pge[i];
 int left= nge[i]-i;
 total2 = (total2+(left*right*1ll*arr[i])%mod)%mod;
 }
 return (total2-total1);
 }
};
