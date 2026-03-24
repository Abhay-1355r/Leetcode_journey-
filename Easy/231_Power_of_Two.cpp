class Solution {
public:
 bool isPowerOfTwo(long long int n) {
 while(n>1){
 if(n%2==1)return false;
 else n=n/2;
 }
 if (n<=0)return false;
 return true;
 }
};
