#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    bool check(vector<int>& nums) {
        int k=0;
        for(int i=0;i<nums.size();i++){
            if( nums[i]>nums[(i+1)%nums.size()]){k++;}
        }
        return k<=1;
    }
};