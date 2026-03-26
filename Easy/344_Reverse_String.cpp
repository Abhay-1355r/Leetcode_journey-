class Solution {
public:
 void f(int l,int r,vector<char>& s){
 if(l>=r)return;
 swap(s[l],s[r]);
 return f(l+1,r-1,s);
 }
 void reverseString(vector<char>& s) {
 f(0,s.size()-1,s);
 }
};
