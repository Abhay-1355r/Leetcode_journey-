class Solution {
public:
 int repeatedStringMatch(string a, string b) {
 int sa= a.size();
 int sb = b.size();
 string temp1=a;
 string temp2=b;
 while(temp2.size()>temp1.size())temp1+=a;
 if (temp1.find(temp2) != std::string::npos) {
 return temp1.size()/sa;
 }
 temp1+=a;
 if (temp1.find(temp2) != std::string::npos) {
 return temp1.size()/sa;
 }
 return -1;
 }
};
