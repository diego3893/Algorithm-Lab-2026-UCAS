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
struct treeNode{
    int l, r;
    ll sum;
    int lc, rc;
};
int build_tree(vector<treeNode>& tree, const vector<ll>& prefix_sum, int l, int r);
void edit_tree(vector<treeNode>& tree, int idx, int val, int root);
ll ask_segment_sum(const vector<treeNode>& tree, int l, int r, int root);

int main(){
    int n;
    scanf("%d", &n);
    vector<ll> arr(n+5);
    vector<ll> prefix_sum(n+5, 0);
    for(int i=1; i<=n; ++i){
        scanf("%lld", &arr[i]);
    }
    prefix_sum[0] = arr[1];
    for(int i=1; i<=n; ++i){
        prefix_sum[i] = prefix_sum[i-1]+arr[i];
    }
    vector<treeNode> tree;
    tree.push_back({-1, -1, -1, -1, -1});
    int root = build_tree(tree, prefix_sum, 1, n);
    int q;
    scanf("%d", &q);
    while(q--){
        int op, op1, op2;
        scanf("%d%d%d", &op, &op1, &op2);
        if(!op){
            edit_tree(tree, op1+1, op2, root);
        }else{
            printf("%lld\n", ask_segment_sum(tree, op1+1, op2+1, root));
        }
    }

    return 0;
}

int build_tree(vector<treeNode>& tree, const vector<ll>& prefix_sum, int l, int r){
    int seg_sum = prefix_sum[r]-prefix_sum[l-1];
    if(l == r){
        tree.push_back({l, r, seg_sum, -1, -1});
        return tree.size()-1;
    }
    int lc, rc;
    int mid = (l+r)/2;
    lc = build_tree(tree, prefix_sum, l, mid);
    rc = build_tree(tree, prefix_sum, mid+1, r);
    tree.push_back({l, r, seg_sum, lc, rc});
    return tree.size()-1;
}

void edit_tree(vector<treeNode>& tree, int idx, int val, int root){
    int lc = tree[root].lc, rc = tree[root].rc;
    int l = tree[root].l, r = tree[root].r;
    tree[root].sum += val;
    int mid = (l+r)/2;
    if(idx <= mid){
        if(lc != -1){
            edit_tree(tree, idx, val, lc);
        }
    }else{
        if(rc != -1){
            edit_tree(tree, idx, val, rc);
        }
    }
    return;
}

ll ask_segment_sum(const vector<treeNode>& tree, int l, int r, int root){
    int tree_l = tree[root].l, tree_r = tree[root].r;
    int lc = tree[root].lc, rc = tree[root].rc;
    if(tree_l==l && tree_r==r){
        return tree[root].sum;
    }
    int mid = (tree_l+tree_r)/2;
    if(mid < l){
        if(rc != -1){
            return ask_segment_sum(tree, l, r, rc);
        }
    }else if(r <= mid){
        if(lc != -1){
            return ask_segment_sum(tree, l, r, lc);
        }
    }else{
        if(lc!=-1 && rc!=-1){
            return ask_segment_sum(tree, l, mid, lc)+ask_segment_sum(tree, mid+1, r, rc);
        }
    }
}