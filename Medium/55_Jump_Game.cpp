class Solution {
public:
 bool canJump(vector<int>&v) {
 int n=v.size();
 int poss=0;
 for(int i=0;i<n;i++){
 if(v[i]+poss==0&&i<n-1)return false;
 if(v[i]>poss){
 poss=v[i];
 }
 poss--;
 }return true;
 }
};
