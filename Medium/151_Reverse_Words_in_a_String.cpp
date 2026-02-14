class Solution {
public:
 string reverseWords(string s) {
 int n=s.size();
 string str="";
 for(int i=n-1;i>=0;i--){
 if((s[i]!=' ')&&i>0&&(s[i-1]==' ')||(i==0)&&(s[i]!=' ')){
 int c=i;
 while(s[c]!=' '&&c<=n-1){
 str+=s[c];
 c++;
 }
 if(i!=0){str+=' ';}
 }
 }
 int m=str.size();
 if(str[m-1]==' ')
 str.pop_back();
 return str;
 }
};
