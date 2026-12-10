#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int findMin(vector<int>& nums) {
     int n=nums.size();
     int ans=nums[0];
     int l=0;
     int r=n-1;
     while(l<=r){
        int m=l+(r-l)/2;
        if (nums[l]<=nums[r]){ans=min(ans,nums[l]);break;}
        else if(nums[l]<=nums[m]){
            ans=min(nums[l],ans);
            l=m+1;
        }
        else{
            ans=min(ans,nums[m]);
            r=m-1;
        }
     }
     return ans;   
    }
};