class Solution {
public:
 int fib(int n) {
 if(n==1||n==0)return n;
 int ans=0,prev1=0,prev2=1;
 for(int i=1;i<n;i++){
 ans=prev1+prev2;
 prev1=prev2;
 prev2=ans;
 }
 return ans;
 }
};
