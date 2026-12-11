/*
Problem: Keys and Lockers (2295A)
Codeforces: https://codeforces.com/problemset/problem/2295/A
Language: C++17 (GCC 7-32)
Verdict: Accepted
Time: 46 ms ms
Memory: 28 KB KB
Approach: Dynamic Programming (Optimal Substructure)
Author: KRISHNADEV_SHARMA
Synced by CodeCrus: https://github.com/Krishnadev-sharma/CodeForces-Problems
*/

#include<bits/stdc++.h>
using namespace std;

void solve(){
    int key;
    cin>>key;
    int ans = INT_MAX;
    for(int i = 0; i < key; i++){
        int locker;
        cin>>locker;
        if(locker%3 != 2){
            ans = min(ans, locker);
        }
    }
    cout<<(ans == INT_MAX ? -1 : ans)<<endl;
}
int main(){
    int t;
    cin>>t;
    while(t--){
        solve();
    }
    return 0;
}