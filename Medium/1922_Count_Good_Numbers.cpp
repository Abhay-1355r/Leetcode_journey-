class Solution {
public:
 long long mod = 1e9 + 7;
 long long power(long long x,long long n){
 if(n==0)return 1;
 x%=mod;
 if(n%2==0)return power((x*x) %mod,n/2);
 return x*power(x,n-1)%mod;
 }
 long long mypow(long long x, long long n) {
 long long m=n;
 if(x==1)return 1;
 if(n<0)m*=-1;
 if(n<0)return 1/power(x,m);
 return power(x,m);
 }
 long long countGoodNumbers(long long n){
 return mypow(5,(n+1)/2)*(mypow(4,n/2))%mod;
 }
};
