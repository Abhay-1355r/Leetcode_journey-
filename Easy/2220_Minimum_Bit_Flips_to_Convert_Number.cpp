class Solution {
public:
 int minBitFlips(int start, int goal) {
 if(start==goal)return 0;
 int x=start^goal,cnt=0;
 while(x>0){
 if(x%2==1)cnt++;
 x=x/2;
 }
 return cnt;
 }
};
