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
struct node{
    int a, b;
    int sum;
    bool operator<(const node& other) const{
        return sum < other.sum;
    }
};

int main(){
    int n;
    scanf("%d", &n);
    vector<node> p(n+5);
    for(int i=1; i<=n; ++i){
        scanf("%d%d", &p[i].a, &p[i].b);
        p[i].sum = p[i].a+p[i].b;
    }
    sort(p.begin()+1, p.begin()+n+1);
    ll ans = INF, S = 0;
    for(int i=1; i<=n; ++i){
        ans = min(ans, p[i].a-S);
        S += p[i].b;
    }
    printf("%lld", ans);

    return 0;
}