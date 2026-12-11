/*
Problem: Banana Boxes (2295B)
Codeforces: https://codeforces.com/problemset/problem/2295/B
Language: C++17 (GCC 7-32)
Verdict: Accepted
Time: 203 ms ms
Memory: 832 KB KB
Approach: Optimized Linear State Traversal
Author: KRISHNADEV_SHARMA
Synced by CodeCrus: https://github.com/Krishnadev-sharma/CodeForces-Problems
*/

#include<bits/stdc++.h>
using namespace std;
 
void solve1(){
    int n;
    cin>>n;
    vector<int> pos(n+1);
    for(int i = 0; i < n; i++){
        int x;
        cin>>x;
        pos[x] = i;
    }
    long long dist = 0;
    int curr = 0;
    for(int i = n; i >= 1; i--){
        dist += abs(pos[i] - curr);
        curr = pos[i];
    }
    cout<<dist<<endl;
 
}
int main(){
    int t;
    cin>>t;
    while(t--){
        solve1();
    }
    return 0;
}