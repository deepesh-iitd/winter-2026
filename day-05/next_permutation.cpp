#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    void nextPermutation(vector<int>& nums) {
        int pivot=-1;
      for(int i=nums.size()-2;i>=0;i--){
        if(nums[i+1]>nums[i]){pivot=i;break;}
      }
      if(pivot!=-1){
      for(int j=nums.size()-1;j>pivot;j--){
        if(nums[j]>nums[pivot]){swap(nums[j],nums[pivot]);break;}
      }}
      int left=pivot+1;
      int right =nums.size()-1;
      while(left<right){
        swap(nums[left],nums[right]);
        left++;right--;
      }
      return;
    }
};