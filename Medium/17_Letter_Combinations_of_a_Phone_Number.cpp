class Solution {
public:
 void fun(vector<string>&v,vector<string>&vec,string digits,int index,string s){
 if(index==digits.size()){
 vec.push_back(s);
 return ;
 }
 int digit=digits[index]-'0';
 for(int i=0;i<v[digit].size();i++){
 fun(v,vec,digits,index+1,s+v[digit][i]);
 }
 }
 vector<string> letterCombinations(string digits) {
 vector<string>v{"","","abc","def","ghi","jkl","mno","pqrs","tuv","wxyz"};
 vector<string>vec;
 string s="";
 fun(v,vec,digits,0,s);
 return vec;
 }
};
