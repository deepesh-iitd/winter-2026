#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    void moveZeroes(vector<int>& nums) {
        int s=0;
        int f=0;
        while(s<nums.size()&& f<nums.size()){
            if (nums[s]==0){
            if(nums[f]!=0){swap(nums[s],nums[f]);s++;f++;}
            else{f++;}
            }
            else{s++;f++;}

        }   
    }
};

// class Solution {
// public:
//     void moveZeroes(vector<int>& nums) {
//         int s = 0;
//         for (int f = 0; f < nums.size(); f++) {
//             if (nums[f] != 0) {
//                 swap(nums[s], nums[f]);
//                 s++;
//             }
//         }
//     }
// };
