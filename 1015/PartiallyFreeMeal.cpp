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
    int a, b;
};

struct tree_node{
    int lidx, ridx, cnt;
    ll sum;
};

bool cmpB(const node &a, const node &b);
int insert(vector<tree_node>& tree, int p, int l, int r, int pos, int val);
ll query(const vector<tree_node>& tree, const vector<int>& val, int p, int l, int r, int k);
void solve(const vector<node>& arr, const vector<tree_node>& tree, const vector<int>& root, const vector<int>& val, vector<ll>& ans, int l, int r, int dl, int dr);

int main(){
    int n;
    scanf("%d", &n);
    vector<node> arr(n+5);
    vector<int> val(n+5, 0), root(n+5, 0);
    vector<ll> ans(n+5, 0);
    vector<tree_node> tree(1);
    tree.reserve(n*32+1);
    for(int i=1; i<=n; ++i){
        scanf("%d%d", &arr[i].a, &arr[i].b);
        val[i] = arr[i].a;
    }
    sort(arr.begin()+1, arr.begin()+n+1, cmpB);
    sort(val.begin()+1, val.begin()+n+1);
    int size = unique(val.begin()+1, val.begin()+n+1)-val.begin()-1;
    val.resize(size+1);
    for(int i=1; i<=n; ++i){
        int pos = lower_bound(val.begin()+1, val.end(), arr[i].a)-val.begin();
        root[i] = insert(tree, root[i-1], 1, size, pos, arr[i].a);
    }
    solve(arr, tree, root, val, ans, 1, n, 1, n);
    for(int i=1; i<=n; ++i){
        printf("%lld\n", ans[i]);
    }

    return 0;
}

bool cmpB(const node &a, const node &b){
    return a.b<b.b;
}

int insert(vector<tree_node>& tree, int p, int l, int r, int pos, int val){
    int idx = tree.size();
    tree.push_back(tree[p]);
    ++tree[idx].cnt;
    tree[idx].sum += val;
    if(l == r){
        return idx;
    }
    int mid = (l+r)/2;
    if(pos <= mid){
        int lidx = insert(tree, tree[p].lidx, l, mid, pos, val);
        tree[idx].lidx = lidx;
    }else{
        int ridx = insert(tree, tree[p].ridx, mid+1, r, pos, val);
        tree[idx].ridx = ridx;
    }
    return idx;
}

ll query(const vector<tree_node>& tree, const vector<int>& val, int p, int l, int r, int k){
    if(k == 0){
        return 0;
    }
    if(l == r){
        return 1LL*k*val[l];
    }
    int mid = (l+r)/2;
    int lidx = tree[p].lidx, ridx = tree[p].ridx;
    if(k <= tree[lidx].cnt){
        return query(tree, val, lidx, l, mid, k);
    }
    return tree[lidx].sum+query(tree, val, ridx, mid+1, r, k-tree[lidx].cnt);
}

void solve(const vector<node>& arr, const vector<tree_node>& tree, const vector<int>& root, const vector<int>& val, vector<ll>& ans, int l, int r, int dl, int dr){
    if(l > r){
        return;
    }
    int mid = (l+r)/2;
    ll best = numeric_limits<ll>::max();
    int pos = max(mid, dl);
    for(int i=max(mid, dl); i<=dr; ++i){
        ll tmp = 1LL*arr[i].a+arr[i].b+query(tree, val, root[i-1], 1, val.size()-1, mid-1);
        if(tmp < best){
            best = tmp;
            pos = i;
        }
    }
    ans[mid] = best;
    solve(arr, tree, root, val, ans, l, mid-1, dl, pos);
    solve(arr, tree, root, val, ans, mid+1, r, pos, dr);
    return;
}
