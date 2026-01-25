class Solution {
public:
 bool rotateString(string s, string goal) {
 string str="";
 int intex=0,flag=0;
 str+=s;str+=s;
 if(s.size()!=goal.size())return false;
 return str.find(goal)!=string::npos;
 }
};
