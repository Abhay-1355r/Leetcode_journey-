class Solution {
public:
 int leastInterval(vector<char>& tasks, int n) {
 vector<int>arr(26);
 for(int i=0;i<tasks.size();i++)arr[tasks[i]-'A']++;
 int ans=0;
 while(true){int sum=0;
 sort(arr.rbegin(),arr.rend());
 for(int i=0;i<26;i++)sum+=arr[i];
 if(sum==0)break;
 int k=n+1;
 for(int j=0;j<26;j++){
 if(arr[j]>0) {
 arr[j]--;
 ans++;
 k--;
 }
 if(k==0)break;
 }
 sum=0;
 for(int i=0;i<26;i++)sum+=arr[i];
 if(sum>0&&k>0)ans+=k;
 }
 return ans;
 }
};
