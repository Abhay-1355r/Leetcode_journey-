class Solution {
public:
 int romanToInt(string s) {
 int n=s.size();
 int count=0;
 vector<int>v(n);
 for(int i=0;i<n;i++){
 if(s[i]=='I')v[i]=1;
 else if(s[i]=='V')v[i]=5;
 else if(s[i]=='X')v[i]=10;
 else if(s[i]=='L')v[i]=50;
 else if(s[i]=='C')v[i]=100;
 else if(s[i]=='D')v[i]=500;
 else if(s[i]=='M')v[i]=1000;
 }
 for(int i=0;i<n-1;i++){
 if(v[i]<v[i+1])count-=v[i];
 else count+=v[i];
 }
 count+=v[n-1];
 return count;
 }
};
