class Solution {
public:
    vector<int> minCosts(vector<int>& cos) {
        for(int i=0;i<cos.size()-1;i++)cos[i+1]=min(cos[i+1],cos[i]);
        return cos;
    }
};
