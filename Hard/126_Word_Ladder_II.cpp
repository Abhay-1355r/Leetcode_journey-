class Solution {
    unordered_map<string,int>mpp;
    vector<vector<string>>ans;
    string b;
private:
    void dfs(string word,vector<string>&seq){
        if(word==b){
            reverse(seq.begin(),seq.end());
            ans.push_back(seq);
            reverse(seq.begin(),seq.end());
            return;
        }
        int level =mpp[word];
        for(int i=0;i<word.size();i++){
                string temp=word;
                for(int j=0;j<26;j++){
                    temp[i]='a'+j;
                    if(mpp.find(temp)!=mpp.end()&&mpp[temp]==level-1){
                        seq.push_back(temp);
                        dfs(temp,seq);
                        seq.pop_back();
                    }
                }
                
            }
        return;
    }
public:
    vector<vector<string>> findLadders(string beginWord, string endWord, vector<string>& wordList) {
        b=beginWord;
        unordered_set<string>st(wordList.begin(),wordList.end());
        queue<string>qu;
        qu.push(beginWord);
        mpp[beginWord]=1;
        st.erase(beginWord);
        while(!qu.empty()){
            string s=qu.front();
            int level= mpp[s];
            qu.pop();
            for(int i=0;i<s.size();i++){
                string temp=s;
                for(int j=0;j<26;j++){
                    temp[i]='a'+j;
                    if(st.count(temp)){
                        qu.push(temp);
                        st.erase(temp);
                        mpp[temp]=level+1;
                    }
                }
            }
        }
        if(mpp.find(endWord)!=mpp.end()){
            vector<string>seq;
            seq.push_back(endWord);
            dfs(endWord,seq);
        }
        return ans;
    }
};
