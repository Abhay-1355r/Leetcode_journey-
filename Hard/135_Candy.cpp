class Solution {
public:
 int candy(vector<int>& v) {
 int n=v.size();
 int sum=1;
 int i=1;
 while(i<n){
 if(v[i]==v[i-1]){
 sum++;
 i++;
 continue;
 }
 int peak=1;
 while(i<n&&v[i]>v[i-1]){
 peak++;
 sum+=peak;
 i++;
 }
 int down=1;
 while(i<n&&v[i]<v[i-1]){
 sum+=down;
 down++;
 i++;
 }
 if(down>peak)sum+=down-peak;
 }
 return sum;

 }
};
