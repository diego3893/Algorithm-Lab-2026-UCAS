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

const ll cost[4][4] = {{0, 3, 2, 4}, {1, 0, 3, 2}, {3, 2, 0, 2}, {1, 3, 2, 0}};
const string pos[6] = {"LR", "LD", "LU", "RD", "RU", "UD"};

int getIdx(char c);

int main(){
    // freopen("data.in", "r", stdin);
    int T;
    scanf("%d", &T);
    while(T--){
        string s;
        cin >> s;
        int len = s.length();
        vector<vector<ll>> dp(len+5); // LR, LD, LU, RD, RU, UD
        for(int i=0; i<=len; ++i){
            dp[i].resize(7);
        }
        for(int i=0; i<6; ++i){
            dp[0][i] = -1;
        }
        dp[0][0] = 0;
        for(int i=1; i<=len; ++i){
            char c = s[i-1];
            for(int j=0; j<6; ++j){ // 当前列
                if(find(pos[j].begin(), pos[j].end(), c) == pos[j].end()){
                    dp[i][j] = -1;
                    continue;
                }
                dp[i][j] = 1e18;
                for(int k=0; k<6; ++k){ // 遍历转移
                    if(dp[i-1][k] == -1){
                        continue;
                    }
                    int old_idx1 = getIdx(pos[k][0]), old_idx2 = getIdx(pos[k][1]);
                    int new_idx1 = getIdx(pos[j][0]), new_idx2 = getIdx(pos[j][1]);
                    ll min_cost = min(dp[i-1][k]+cost[old_idx1][new_idx1]+cost[old_idx2][new_idx2],
                                        dp[i-1][k]+cost[old_idx1][new_idx2]+cost[old_idx2][new_idx1]);
                    dp[i][j] = min(dp[i][j], min_cost);
                }
                dp[i][j]++;
            }
        }
        ll ans = 1e18;
        for(int i=0; i<6; ++i){
            if(dp[len][i] == -1){
                continue;
            }
            ans = min(ans, dp[len][i]);
        }
        printf("%lld\n", ans);
        // for(int i=0; i<=len; ++i){
        //     for(int j=0; j<6; ++j){
        //         printf("%lld ", dp[i][j]);
        //     }
        //     printf("\n");
        // }
    }

    return 0;
}

int getIdx(char c){
    if(c == 'L'){
        return 0;
    }
    if(c == 'R'){
        return 1;
    }
    if(c == 'U'){
        return 2;
    }
    return 3;
}