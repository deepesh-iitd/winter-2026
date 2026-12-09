#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int subarraySum(vector<int>& nums, int k) {
        int n=nums.size();
        int count=0;
        unordered_map<int,int> m;
        int curr_sum=0;
        m[0]=1;
        for(int i=0;i<n;i++){
            curr_sum+=nums[i];
            if(m.count(curr_sum-k)){count=count+m[curr_sum-k];}
            m[curr_sum]++;
        }
        return count;
    }
};