#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int findMaxConsecutiveOnes(vector<int>& nums) {
        int count_new=0;
        int ans=0;
        for(int i=0;i<nums.size();i++){
            if(nums[i]==1){count_new++;}
            else{ans=max(ans,count_new);count_new=0;}  
        }
        return max(ans,count_new);
    }
};