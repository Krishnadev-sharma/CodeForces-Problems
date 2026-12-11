/*
Problem: Tedious Problem (2295C)
Codeforces: https://codeforces.com/problemset/problem/2295/C
Language: C++17 (GCC 7-32)
Verdict: Accepted
Time: 250 ms ms
Memory: 2076 KB KB
Approach: Optimized Linear State Traversal
Author: KRISHNADEV_SHARMA
Synced by CodeCrus: https://github.com/Krishnadev-sharma/CodeForces-Problems
*/

#include<bits/stdc++.h>
using namespace std;

void solve2(){
    long long n,x;
    cin>>n>>x;
    vector<long long> a(n);
    for(int i = 0; i < n; i++){
        cin>>a[i];
    }
    string ans = "-";
    long long prev = a[0];
    for(int i = 1; i < n; i++){
        long long best = LLONG_MAX;
        char c = '?';
            if(a[i] >= prev && a[i] < best){
                best = a[i];
                c = '-';
            }
            if(a[i]+x >= prev && a[i]+x < best){
                best = a[i]+x;
                c = '+';
            }
            if(a[i] * x >= prev && a[i]*x < best){
                best = a[i]*x;
                c = '*';
            }
            if(c == '?'){
                cout<<-1<<endl;
                return;
            }
            ans += c;
            prev = best;
        }
    cout<<ans<<endl;
}
int main(){
    int t;
    cin>>t;
    while(t--){
        solve2();
    }
    return 0;
}