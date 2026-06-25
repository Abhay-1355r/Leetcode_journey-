class Solution {
public:
 string countAndSay(int n) {
 string temp="1";
 string ans="";
 for(int i=1;i<n;i++){
 int count=1;
 ans="";
 for(int j=1;j<temp.size();j++){
 if(temp[j]==temp[j-1]){
 count++;
 } else {
 ans+=to_string(count)+temp[j-1];
 count=1;
 }
 }
 ans+=to_string(count)+temp.back();
 temp=ans;
 cout<<temp<<endl;
 }
 return temp;
 }
};
