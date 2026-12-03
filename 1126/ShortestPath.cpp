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

using namespace std;
using ll = long long;
#define INF 0x7ffffff
struct edge{
    int u, v, w;
    bool operator> (const edge& other) const{
        return w > other.w;
    }
};

int main(){
    int n, m, s, t;
    scanf("%d%d%d%d", &n, &m, &s, &t);
    vector<vector<edge>> g(n+5);
    priority_queue<edge, vector<edge>, greater<edge>> q;
    for(int i=1; i<=m; ++i){
        edge e;
        scanf("%d%d%d", &e.u, &e.v, &e.w);
        g[e.u].push_back(e);
    }
    vector<int> dis(n+5, INF);
    dis[s] = 0;
    vector<int> flag(n+5, 0);
    q.push({s, s, 0});
    while(!q.empty()){
        edge top = q.top();
        q.pop();
        int v = top.v;
        if(flag[v]){
            continue;
        }
        flag[v] = 1;
        for(int i=0; i<g[v].size(); ++i){
            edge e = g[v][i];
            int uu = e.u, vv = e.v, ww = e.w;
            if(dis[vv] > dis[uu]+ww){
                dis[vv] = dis[uu]+ww;
                q.push({uu, vv, dis[vv]});
            }
        }
    }
    if(dis[t] == INF){
        printf("-1");
    }else{
        printf("%d", dis[t]);
    }

    return 0;
}