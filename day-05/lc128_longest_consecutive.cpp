#include <bits/stdc++.h>
using namespace std;
class Solution {
public:
    int longestConsecutive(vector<int>& nums) {
        int ans=0;
        unordered_set<int> s (nums.begin(),nums.end());
        int n=s.size();
        for(int p:s){
            if(!s.count(p-1)){
            int cnt=1;
            while(s.count(p+1)){cnt++;p++;}
            ans=max(ans,cnt);
            if(ans>n/2){break;}
            }
        }
        return ans;
    }
};