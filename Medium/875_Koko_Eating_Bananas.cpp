class Solution {
public:
 int minEatingSpeed(vector<int>& piles, int h) {
 long long n=piles.size();
 sort(piles.begin(),piles.end());
 long long int low=1,high=piles[n-1],ans;
 while(low<=high){
 long long int mid=low+(high-low)/2;
 long long int t=0;
 for(int i=0;i<n;i++){
 t+=ceil((double)piles[i]/(double)mid);
 }
 if(t<=h){
 ans=mid;
 high=mid-1;
 }else low=mid+1;
 }
 return ans;
 }
};
