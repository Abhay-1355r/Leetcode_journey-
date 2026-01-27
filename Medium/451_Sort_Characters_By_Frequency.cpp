class Solution {
public:
 static bool cmp(pair<char,int> a, pair<char,int> b) {
 if(a.second != b.second)
 return a.second > b.second; // frequency descending
 return a.first < b.first; // value ascending if tie
 }
 string frequencySort(string s) {
 int n=s.size();
 map<char,int>mpp;
 sort(s.begin(),s.end());
 for(int i=0;i<n;i++)mpp[s[i]]++;
 vector<pair<char,int>>vec;

 for(auto it : mpp)vec.push_back({it.first,it.second});
 sort(vec.begin(),vec.end(), cmp);
 string str="";
 for(auto it:vec){
 while(it.second--){
 str+=it.first;
 }
 }
 return str;
 }
};
