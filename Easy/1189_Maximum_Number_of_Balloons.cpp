class Solution {
public:
 int maxNumberOfBalloons(string text) {
 int arr[26]={0};
 for(int i=0;i<text.size();i++){
 arr[text[i]-'a']++;
 }
 int mini=INT_MAX;
 mini=min(arr['b'-'a'],mini);
 mini=min(arr['a'-'a'],mini);
 mini=min(arr['l'-'a']/2,mini);
 mini=min(arr['o'-'a']/2,mini);
 mini=min(arr['n'-'a'],mini);
 return mini;
 }
};
