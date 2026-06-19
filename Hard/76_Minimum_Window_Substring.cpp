class Solution {
public:
 string minWindow(string s, string t) {
 int n=s.size(),m=t.size(),r=0,l=0,ans=-1,cnt=0,len=INT_MAX;
 int mpp[256]={0};
 for(int i=0;i<m;i++)mpp[t[i]]++;
 while(r<n){
 if(mpp[s[r]]>0){
 cnt++;
 }
 mpp[s[r]]--;
 while(l<n&&cnt==m){
 if(r-l+1<len){
 len=r-l+1;
 ans=l;
 }
 mpp[s[l]]++;
 if(mpp[s[l]]>0)cnt--;
 l++;
 }
 r++;
 }
 return ans==-1?"":s.substr(ans,len);
 }
};
