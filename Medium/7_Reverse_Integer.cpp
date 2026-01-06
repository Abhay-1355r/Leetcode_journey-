class Solution {
public:
 long long int reverse(long long int x) {
 long long int n=abs(x),sum=0;
 while(n>0){
 sum=10*sum+n%10;
 n=n/10;
 if (sum>INT_MAX||sum<INT_MIN) return 0;
 }
 if(x>0)return sum;
 else return -1*sum;
 }
};
