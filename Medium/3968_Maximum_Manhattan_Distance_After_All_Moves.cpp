class Solution {
public:
 int maxDistance(string moves) {
 int hor=0,ver=0,random=0;
 for(int i=0;i<moves.size();i++){
 if(moves[i]=='U')ver++;
 if(moves[i]=='D')ver--;
 if(moves[i]=='R')hor++;
 if(moves[i]=='L')hor--;
 if(moves[i]=='_')random++;
 }
 return abs(hor)+abs(ver)+random;
 }
};
