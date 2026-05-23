class Solution {
public:
 int trap(vector<int>& height) {
 int n=height.size();
 vector<int>v1(n);
 vector<int>v2(n);
 for(int i=0;i<n;i++){
 if(i==0)v1[0]=height[0];
 else v1[i]=max(height[i],v1[i-1]);
 // std::cout<<v1[i];
 }

 for(int i=n-1;i>=0;i--){
 if(i==n-1)v2[n-1]=height[n-1];
 else v2[i]=max(height[i],v2[i+1]);
 // std::cout<<v2[i];
 }
 int sum=0;
 for(int i=0;i<n;i++){
 int temp=min(v1[i],v2[i])-height[i];
 if(temp>0)sum+=temp;
 }
 return sum;
 }
};
