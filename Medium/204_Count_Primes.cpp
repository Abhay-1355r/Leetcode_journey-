class Solution {
public:
 int countPrimes(int n){
 vector<int> prime(n + 1, 1);
 if(n<3)return 0;
 prime[0] =0;
 prime[1] = 0;
 for(int i=2;i*i<n;i++){
 if(prime[i]==1){
 for(int j=i*i;j<n;j+=i){
 prime[j]=0;
 }
 }
 }
 int count=0;
 for(int i=2;i<n;i++){
 if(prime[i]==1)count++;
 }
 return count;
 }
 // bool isprime(int n){
 // if(n==2||n==3)return true;
 // for(int i=2;i*i<=n;i++){
 // if(n%i==0)return false;
 // }
 // return true;
 // }
 // int countPrimes(int n) {
 // if(n==0||n==1)return 0;
 // int count=0;
 // for(int i=1;i<n;i++){
 // if(isprime(i)&&i>1){
 // count++;
 // }
 // }
 // return count;
};
