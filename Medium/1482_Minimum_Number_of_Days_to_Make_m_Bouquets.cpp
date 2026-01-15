class Solution {
public:

 bool possible(vector<int>a,int mid,int m,int k){
 int cnt=0,nobf=0;
 int n = a.size();
 for(int i=0;i<n;i++){
 if(a[i]<=mid){cnt++;}
 else {nobf+=(cnt/k);cnt=0;}
 }
 nobf+=(cnt/k);
 return m<=nobf;
 }
 int minDays(vector<int>& a, int m, int k) {
 int n=a.size(),mid;
 int min=INT_MAX,max=INT_MIN;
 for(int i=0;i<n;i++){
 if(a[i]<min) min=a[i];
 if(a[i]>max) max=a[i];
 }
 int low=min,high=max,ans=max;
 if(n<(1ll*m*1ll*k)) return -1;
 while(low<=high){
 mid=low+(high-low)/2;
 if(possible(a,mid,m,k)){
 ans=mid;
 high=mid-1;
 }else low=mid+1;
 }
 return ans;
 }
};
