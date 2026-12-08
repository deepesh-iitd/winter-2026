#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int maxSubArray(vector<int>& nums) {
        int curr_sum=0;
        int maxsum=nums[0];
        for(int i=0;i<nums.size();i++){
            curr_sum+=nums[i];
            maxsum=max(maxsum,curr_sum);
            if(curr_sum<0){curr_sum=0;}
        }
        return maxsum;
    }
};
// class Solution {
// public:
//     int maxSubArray(vector<int>& nums) {
//         int st = 0, s = 0, e = 0;
//         int curr_sum = 0;
//         int maxsum = INT_MIN;

//         for (int i = 0; i < nums.size(); i++) {
//             curr_sum += nums[i];

//             if (curr_sum >= maxsum) {
//                 maxsum = curr_sum;
//                 s = st;
//                 e = i;
//             }

//             if (curr_sum <= 0) {
//                 curr_sum = 0;
//                 st = i + 1;
//             }
//         }
//         return maxsum;
//     }
// };
// class Solution {
// public:
//     int maxSubArray(vector<int>& nums) {
//         int st = 0, s = 0, e = 0;
//         int curr_sum = 0;
//         int maxsum = INT_MIN;

//         for (int i = 0; i < nums.size(); i++) {
//             curr_sum += nums[i];

//             if (curr_sum > maxsum) {
//                 maxsum = curr_sum;
//                 s = st;
//                 e = i;
//             } else if (curr_sum == maxsum && (i - st) > (e - s)) {
//                 s = st;
//                 e = i;
//             }

//             if (curr_sum < 0) {
//                 curr_sum = 0;
//                 st = i + 1;
//             }
//         }
//         return maxsum;
//     }
// };
// class Solution {
// public:
//     int maxSubArray(vector<int>& nums) {
//         int st = 0, s = 0, e = 0;
//         int curr_sum = 0;
//         int maxsum = INT_MIN;

//         for (int i = 0; i < nums.size(); i++) {
//             curr_sum += nums[i];

//             if (curr_sum > maxsum) {
//                 maxsum = curr_sum;
//                 s = st;
//                 e = i;
//             } else if (curr_sum == maxsum && (i - st) < (e - s)) {
//                 s = st;
//                 e = i;
//             }

//             if (curr_sum <= 0) {
//                 curr_sum = 0;
//                 st = i + 1;
//             }
//         }
//         return maxsum;
//     }
// };
