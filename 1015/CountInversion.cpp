#include <cstdio>
#include <iostream>
#include <algorithm>
#include <cmath>
#include <vector>
#include <string>
#include <cstring>

using namespace std;
using ll = long long;

void msort(vector<ll>& arr, ll& ans, int l, int r);

int main(){
    // freopen("data.in", "r", stdin);
    int n;
    scanf("%d", &n);
    vector<ll> arr(n+5, 0);
    for(int i=1; i<=n; ++i){
        scanf("%lld", &arr[i]);
    }
    ll ans = 0;
    msort(arr, ans, 1, n);
    printf("%lld", ans);

    return 0;
}

void msort(vector<ll>& arr, ll& ans, int l, int r){
    if(l >= r){
        return;
    }
    int mid = (l+r)/2;
    msort(arr, ans, l, mid);
    msort(arr, ans, mid+1, r);

    int lidx = l, ridx = mid+1;
    int idx = 1;
    vector<ll> tmp(r-l+5, 0);
    for(int i=l; i<=mid; ++i){
        while(ridx<=r && arr[i]>3*arr[ridx]){
            ++ridx;
        }
        ans += ridx-(mid+1);
    }
    ridx = mid+1;
    while(lidx<=mid && ridx<=r){
        if(arr[lidx] <= arr[ridx]){
            tmp[idx++] = arr[lidx++];
        }else{
            tmp[idx++] = arr[ridx++];
        }
    }
    while(lidx <= mid){
        tmp[idx++] = arr[lidx++];
    }
    while(ridx <= r){
        tmp[idx++] = arr[ridx++];
    }
    for(int i=l; i<=r; ++i){
        arr[i] = tmp[i-l+1];
    }
    return;
}