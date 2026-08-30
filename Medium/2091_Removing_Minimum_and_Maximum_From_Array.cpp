class Solution {
public:
    int minimumDeletions(vector<int>& v) {
        int n=v.size();
        int small_index=0;
        int large_index=0;
        int smallest=INT_MAX;
        int largest=INT_MIN;
        for(int i=0;i<n;i++){
            if(v[i]<smallest){
                smallest=v[i];
                small_index=i;
            }
            if(v[i]>largest){
                largest=v[i];
                large_index=i;
            }
        }
        int remove_from_fwd=max(large_index,small_index)+1;
        int remove_from_end=n-min(large_index,small_index);
        int remove_from_both_side=min(large_index,small_index)+1+n-max(large_index,small_index);
        return min({remove_from_fwd,remove_from_end,remove_from_both_side});
    }
};
