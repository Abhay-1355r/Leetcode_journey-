class Solution {
public:
 int characterReplacement(string s, int k) {
 int n = s.size();
 int hash[26] = {0};
 int l = 0, r = 0, ans = 0, freq = 0;
 while (r < n) {
 hash[s[r] - 'A']++;
 int len = r - l + 1;
 freq = max(freq, hash[s[r] - 'A']);
 while (l < n &&len - freq > k) {
 hash[s[l] - 'A']--;
 l++;
 len--;
 }
 ans = max(ans, r - l + 1);
 r++;
 }
 return ans;
 }
};
