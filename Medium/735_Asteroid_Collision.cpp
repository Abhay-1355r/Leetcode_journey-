class Solution {
public:
 vector<int> asteroidCollision(vector<int>& asteroid) {
 stack<int>st;
 int n=asteroid.size();
 for(int i=0;i<n;i++){
 if(st.empty()||st.top()*asteroid[i]>0)st.push(asteroid[i]);
 else{
 if(st.top()<0&&asteroid[i]>0)st.push(asteroid[i]);
 else {
 int flag=1;
 while(flag){
 if(st.empty()){
 st.push(asteroid[i]);
 flag=0;
 }
 else if(st.top()+(asteroid[i])==0){
 st.pop();
 flag=0;
 }
 else if(st.top()>0&&st.top()<abs(asteroid[i]))
 st.pop();
 else { 
 if(st.top() < 0) st.push(asteroid[i]);
 flag=0;
 }
 }
 }
 }
 }
 vector<int>v;
 while(st.size()>0){
 v.push_back(st.top());
 st.pop();
 }
 reverse(v.begin(),v.end());
 return v;
 }
};
