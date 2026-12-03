#include <cstdio>
#include <iostream>
#include <algorithm>
#include <cmath>
#include <vector>
#include <string>
#include <cstring>
#include <limits>
#include <array>

using namespace std;
using ll = long long;

int main(){
    int T;
    scanf("%d", &T);
    const int INF = 1000000000;
    const array<int, 8> bitCount = {0, 1, 1, 2, 1, 2, 2, 3};
    while(T--){
        int n;
        scanf("%d", &n);
        array<int, 8> dp;
        dp.fill(INF);
        dp[0] = 0;
        for(int i=0; i<n; ++i){
            int stones;
            scanf("%d", &stones);
            array<int, 8> next;
            next.fill(INF);
            int maxStart = i+3<n ? 1 : 0;
            for(int mask=0; mask<8; ++mask){
                if(dp[mask] == INF){
                    continue;
                }
                for(int start=0; start<=maxStart; ++start){
                    int remaining = stones-bitCount[mask]-start;
                    if(remaining < 0){
                        continue;
                    }
                    int cost = remaining==1 ? 1 : 0;
                    int nextMask = ((mask << 1) | start) & 7;
                    next[nextMask] = min(next[nextMask], dp[mask]+cost);
                }
            }
            dp = next;
        }
        printf("%d\n", dp[0]);
    }
    return 0;
}