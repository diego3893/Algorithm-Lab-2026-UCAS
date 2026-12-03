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
struct node{
    ll dis;
    int l, r;
    bool operator<(const node& other) const{
        return dis<other.dis;
    }
};

ll search(ll l, ll r, vector<ll>& stone, int m, int n);
int check(ll d, vector<ll>& stone, int m, int n);

int main(){
    int n, m, l;
    scanf("%d%d%d", &l, &n, &m);
    vector<ll>stone(n+5);
    stone[1] = 0, stone[n+2] = (ll)l;
    for(int i=2; i<=n+1; ++i){
        scanf("%lld", &stone[i]);
    }
    sort(stone.begin()+1, stone.begin()+n+2+1);
    ll minn = 0, maxn = (ll)l;
    printf("%lld", search(minn, maxn, stone, m, n));

    return 0;
}

ll search(ll l, ll r, vector<ll>& stone, int m, int n){
    if(l == r){
        return l;
    }
    ll mid = l+(r-l+1)/2;
    if(check(mid, stone, m, n)){
        return search(mid, r, stone, m, n);
    }else{
        return search(l, mid-1, stone, m, n);
    }
}

int check(ll d, vector<ll>& stone, int m, int n){
    int last = 1, removed = 0;
    for(int i=2; i<=n+2; ++i){
        if(stone[i]-stone[last] < d){
            removed++;
        }else{
            last = i;
        }
    }
    return removed<=m;
}