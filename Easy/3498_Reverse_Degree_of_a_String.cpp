class Solution {
public:
    int reverseDegree(string s) {
        int counter=0;
        for(int i=0;i<s.size();i++){
            counter+=(i+1)*(26-s[i]+'a');
        }
        return counter;
    }
};
