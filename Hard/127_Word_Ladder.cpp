class Solution {
public:
    int ladderLength(string beginWord, string endWord, vector<string>& wordList) {
        queue<pair<string,int>>qu;
        int ans=1;
        int n=wordList.size();
        unordered_set<string>st(wordList.begin(), wordList.end());
        qu.push({beginWord,1});
        st.erase(beginWord);
        while(!qu.empty()){
            string s=qu.front().first;
            int ans=qu.front().second;
            if(s==endWord)return ans;
            qu.pop();
            for(int i=0;i<s.size();i++){
                string temp=s;
                for(int j=0;j<26;j++){
                    temp[i]='a'+j;
                    if(st.find(temp)!=st.end()){
                        qu.push({temp,ans+1});
                        st.erase(temp);
                    }
                }
            }
        }
        return 0;
    }
};
