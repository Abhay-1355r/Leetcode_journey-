class Solution {
public:
 string longestCommonPrefix(vector<string>& strs) {
 if(strs.empty())return "";
 string s="";
 int n=strs.size();
 for(int i=0;i<200;i++){
 char c = strs[0][i];
 int flag=0;
 for(int j=0;j<n;j++){
 if(c!=strs[j][i]||i==strs[j].length()){
 flag=1;
 return s;
 }
 }
 if(flag==0)s+=strs[0][i];
 }
 return s;
 }
};
