class Solution {
 private:
 int firstdigit(long long sum){
 int ans=0;
 while(sum>0){
 ans=sum%10;
 sum/=10;
 }
 return ans;
 }
public:
 int countValidSubarrays(vector<int>& nums, int x) {
 long long sum=0,ans=0;
 vector<long long>temp;
 temp.push_back(1ll*0);
 for(int i=0;i<nums.size();i++){
 sum+=nums[i];
 temp.push_back(sum);
 }
 for(int i=0;i<=nums.size()-1;i++){
 for(int j=i+1;j<=nums.size();j++){
 sum=temp[j]-temp[i];
 if(firstdigit(sum)==x&&sum%10==x)ans++;
 }
 cout<<temp[i]<<" ";
 }
 cout<<temp[nums.size()];
 return ans;
 }
};
