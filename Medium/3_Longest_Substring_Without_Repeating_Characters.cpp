class Solution {
public:
 int lengthOfLongestSubstring(string s) {
 if(s.size()==0)return 0; 
 vector<int>arr(256);
 int i=0,j=1;
 int ans=1;
 arr[s[0]]++;
 while(j<s.size()){
 arr[s[j]]++;
 for(int k=0;k<256;k++){
 if(arr[k]==2){
 while(s[i]!=s[j]){
 arr[s[i]]--;
 i++;
 }
 arr[s[i]]--;
 i++;
 }
 }
 int sum=0;
 for(int k=0;k<256;k++)sum+=arr[k];
 ans=max(ans,sum);
 j++;
 }
 return ans;
 }
};
