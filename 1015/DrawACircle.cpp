#include <cstdio>
#include <iostream>
#include <algorithm>
#include <cmath>
#include <vector>
#include <string>
#include <cstring>
#include <limits>

using namespace std;
struct node{
    double x, y;
};
double calc_dis_pow(node a, node b);
bool cmpX(const node &a, const node &b);
bool cmpY(const node &a, const node &b);
double solve(vector<node>& coord, int l, int r);

int main(){
    int n;
    scanf("%d", &n);
    vector<node> coord(n+5);
    for(int i=1; i<=n; ++i){
        scanf("%lf%lf", &coord[i].x, &coord[i].y);
    }
    sort(coord.begin()+1, coord.begin()+1+n, cmpX);
    printf("%.3f", sqrt(solve(coord, 1, n))/2.0);

    return 0;
}

double calc_dis_pow(node a, node b){
    double dis;
    double dx = a.x-b.x, dy = a.y-b.y;
    dis = pow(dx, 2)+pow(dy, 2);
    return dis;
}

bool cmpX(const node &a, const node &b){
    return a.x<b.x;
}

bool cmpY(const node &a, const node &b){
    return a.y<b.y;
}

double solve(vector<node>& coord, int l, int r){
    double best = numeric_limits<double>::infinity();
    if(r-l+1 <= 3){
        for(int i=l; i<=r; ++i){
            for(int j=i+1; j<=r; ++j){
                double tmp = calc_dis_pow(coord[i], coord[j]);
                best = min(best, tmp);
            }
        }
        sort(coord.begin()+l, coord.begin()+r+1, cmpY);
        return best;
    }
    int mid = (l+r)/2;
    double midX = coord[mid].x;
    double left_best = solve(coord, l, mid), right_best = solve(coord, mid+1, r);
    best = min(left_best, right_best);
    vector<node> tmp(r-l+5);
    merge(coord.begin()+l, coord.begin()+mid+1,
            coord.begin()+mid+1, coord.begin()+r+1,
            tmp.begin()+1, cmpY);
    for(int i=l; i<=r; ++i){
        coord[i] = tmp[i-l+1];
    }

    int cnt = 0;
    for(int i=l; i<=r; ++i){
        double dx = coord[i].x-midX;
        if(pow(dx, 2) < best){
            tmp[++cnt] = coord[i];
        }
    }
    for(int i=1; i<=cnt; ++i){
        for(int j=i+1; j<=cnt; ++j){
            double dy = tmp[j].y-tmp[i].y;
            if(pow(dy, 2) >= best){
                break;
            }
            best = min(best, calc_dis_pow(tmp[i], tmp[j]));
        }
    }
    return best;
}
