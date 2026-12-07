
// class Solution {
// public:
//     int majorityElement(vector<int>& nums) {
//      unordered_map<int,int> m;
//      int limit=nums.size()/2;
//      for(int i=0;i<nums.size();i++){
//         if(++m[nums[i]]>limit){return nums[i];}
//      }  
//      return -1; 
//     }
// };
#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int majorityElement(vector<int>& nums) {
        int candidate=nums[0];
        int count=0;
        for(auto &num:nums){
            if(count==0){candidate=num;}
            if(num==candidate){count++;}
            else if(num!=candidate){count--;}
        }
        return candidate;
    }
};