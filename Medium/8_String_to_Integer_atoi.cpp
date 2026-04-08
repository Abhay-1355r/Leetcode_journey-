class Solution {
public:
 long long fun(string s,int i,int sign,int ans){
 if(i>=s.size()||s[i]<'0'||s[i]>'9')return sign*ans;
 int digit=s[i]-'0';
 if(ans>214748364||(ans==214748364&&digit>7)){
 return (sign==1)?INT_MAX:INT_MIN;
 }
 ans=ans*10+(int)(s[i]-'0');
 return fun(s,i+1,sign,ans);
 }
 int myAtoi(string s) {
 long long ans=0,sign=1;
 int i=0;
 while(s[i]==' ')i++;
 if(s[i]=='-'){
 sign=-1;
 i++;
 }else if(s[i]=='+'){
 sign=+1;
 i++;
 }
 ans=fun(s,i,sign,ans);
 return ans;
 }
};
