#include <cstdio>
#include <iostream>
#include <algorithm>
#include <cmath>
#include <vector>
#include <string>
#include <cstring>
#include <limits>

using namespace std;
using ll = long long;
ll solve(const vector<ll>& b, ll l, ll r, int n, int k);
bool check(const vector<ll>& b, ll d, int n, int k);

int main(){
    ll ubound = 1e9, lbound = 0;
    int n, k;
    scanf("%d%d", &n, &k);
    vector<ll> b(2*n*k+5);
    for(int i=1; i<=2*n*k; ++i){
        scanf("%lld", &b[i]);
    }
    sort(b.begin()+1, b.begin()+1+2*n*k);
    printf("%lld", solve(b, lbound, ubound, n, k));

    return 0;
}

bool check(const vector<ll>& b, ll d, int n, int k){
    int idx = 1, cnt = 0;
    while(idx < 2*n*k){
        if(b[idx+1]-b[idx] <= d){
            cnt++;
            idx += 2;
        }else{
            idx++;
        }
        if(idx-1 > 2*cnt*k){
            return false;
        }
        if(cnt >= n){
            return 1;
        }
    }
    return 0;
}

ll solve(const vector<ll>& b, ll l, ll r, int n, int k){
    if(l >= r){
        return l;
    }
    ll mid = (l+r)/2;
    if(check(b, mid, n, k)){
        return solve(b, l, mid, n, k);
    }else{
        return solve(b, mid+1, r, n, k);
    }
}