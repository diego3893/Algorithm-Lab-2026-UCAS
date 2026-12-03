#include <cstdio>
#include <iostream>
#include <algorithm>
#include <cmath>
#include <vector>
#include <string>
#include <cstring>
#include <limits>
#include <array>
#include <queue>
#include <set>

using namespace std;
using ll = long long;
#define INF 0x7ffffff
bool cmp(const int& a, const int& b);

int main(){
    int n, m;
    scanf("%d%d", &n, &m);
    vector<int> num(n*m+1);
    for(int i=1; i<=n*m; ++i){
        scanf("%d", &num[i]);
    }
    sort(num.begin()+1, num.begin()+n*m+1, cmp);
    int k = m/2+1;
    ll ans = 0;
    for(int i=1; i<=n; ++i){
        ans += num[i*k];
    }
    printf("%lld\n", ans);

    return 0;
}

bool cmp(const int& a, const int& b){
    return a>b;
}
