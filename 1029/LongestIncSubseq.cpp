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

int main(){
    int n;
    scanf("%d", &n);
    vector<int> dp(n+5, 1);
    vector<int> arr(n+5, 0);
    for(int i=1; i<=n; ++i){
        scanf("%d", &arr[i]);
        for(int j=1; j<=i-1; ++j){
            if(arr[j] < arr[i]){
                dp[i] = max(dp[i], dp[j]+1);
            }
        }
    }
    int ans = -1;
    for(int i=1; i<=n; ++i){
        ans = max(ans, dp[i]);
    }
    printf("%d", ans);
    return 0;
}