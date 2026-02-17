class Solution {
public:
 double power(double x,long long n){
 if(n==0)return 1;
 if(n%2==0)return power(x*x,n/2);
 return x*power(x,n-1);
 }
 double myPow(double x, long long n) {
 long long m=n;
 if(x==1)return 1;
 if(n<0)m*=-1;
 if(n<0)return 1/power(x,m);
 return power(x,m);
 }
};
