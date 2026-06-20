class Solution {
public:
 bool lemonadeChange(vector<int>& bills) {
 int a=0,b=0,c=0;
 for(int i=0;i<bills.size();i++){
 if(bills[i]==5){
 a++;
 }else if(bills[i]==10){
 a--;
 b++;
 }else if(bills[i]==20){
 if(b>0){
 b--;
 a--;
 c++;
 }else{
 a-=3;
 c++;
 }
 }
 if(a<0||b<0||c<0){
 return false;
 }
 }
 return true;
 }
};
