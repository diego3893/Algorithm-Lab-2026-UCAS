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
    int x, y, p;
};

int main(){
    int x, y;
    int n;
    scanf("%d%d%d", &x, &y, &n);
    vector<node>food(n+5);
    constexpr int INF = 1000000000;
    vector<vector<int>> dp(x+1, vector<int>(y+1, INF));
    dp[0][0] = 0;
    for(int i=1; i<=n; ++i){
        scanf("%d%d%d", &food[i].x, &food[i].y, &food[i].p);
    }
    for(int i=1; i<=n; ++i){
        for(int a=x; a>=0; --a){
            for(int b=y; b>=0; --b){
                int needX = max(0, a-food[i].x);
                int needY = max(0, b-food[i].y);
                dp[a][b] = min(dp[a][b], food[i].p+dp[needX][needY]);
            }
        }
    }
    printf("%d", dp[x][y]);
    return 0;
}
