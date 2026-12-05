#include<iostream>
#include<vector>
#include<unordered_map>
#include<queue>
#include<stack>
#include<set>
using namespace std;
int main(){
    int n;
    cin >>n;
    vector<int> nums(n,0);
    for(int i=0;i<n;i++){
    cin >>nums[i];}
    unordered_map<int , int> freq;
    for(int i=0;i<n;i++){
        // if(freq.count(nums[i])==0){
        // freq[nums[i]]=1;}
        // else{freq[nums[i]]+=1;}
        freq[nums[i]]++;
    }
    set<int> asen;
    for(int i=0;i<n;i++){
        asen.insert(nums[i]);
    }
    priority_queue<int> two_ln;
    for(int x:asen){
        two_ln.push(x);
    }
    stack<int> rev;
    for(int i=0;i<n;i++){
        rev.push(nums[i]);
    }
    for(auto &p:freq){
    cout<<p.first<<"->"<<p.second<<endl;}
    for(auto &p:asen){
        cout<<p<<endl;
    }
    int first_n_largest_no=2;
    while(first_n_largest_no>0 && !two_ln.empty()){
        cout<<two_ln.top()<<endl;
        two_ln.pop();
        first_n_largest_no--;
    }
    while(!rev.empty()){
        cout<<rev.top()<<endl;
        rev.pop();
    }
    return 0;
}