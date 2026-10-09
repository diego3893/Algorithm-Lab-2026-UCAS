#include <cstdio>
#include <iostream>
#include <algorithm>
#include <vector>
using namespace std;

struct node{
    int val;
    int idx;
};
void max_heap_up(int p, vector<node>& heap, vector<int>& idx2heap);
void max_heap_down(int p, vector<node>& heap, int size, vector<int>& idx2heap);
void min_heap_up(int p, vector<node>& heap, vector<int>& idx2heap);
void min_heap_down(int p, vector<node>& heap, int size, vector<int>& idx2heap);

int main(){
    int n, k;
    scanf("%d%d", &n, &k);
    vector<node> min_heap(n+5);
    vector<node> max_heap(n+5);
    vector<int> min_idx2heap(n+5);
    vector<int> max_idx2heap(n+5);
    vector<int> arr(n+5, 0);
    for(int i=1; i<=n; ++i){
        scanf("%d", &arr[i]);
        min_idx2heap[i] = i;
        max_idx2heap[i] = i;
    }
    for(int i=k+1; i<=n; ++i){
        min_heap[i-k].val = arr[i];
        min_heap[i-k].idx = i;
        max_heap[i-k].val = arr[i];
        max_heap[i-k].idx = i;
        min_idx2heap[i] = i-k;
        max_idx2heap[i] = i-k;
    }
    int size = n-k;
    for(int i=size/2; i>=1; --i){
        max_heap_down(i, max_heap, size, max_idx2heap);
        min_heap_down(i, min_heap, size, min_idx2heap);
    }// arr的k+1~n被放入堆的1~n-k
    int ans = max_heap[1].val-min_heap[1].val;
    for(int i=1; i<n-k+1; ++i){
        int min_swap_idx_heap = min_idx2heap[k+i];
        min_idx2heap[k+i] = 0;
        min_idx2heap[i] = min_swap_idx_heap;
        min_heap[min_swap_idx_heap].val = arr[i];
        min_heap[min_swap_idx_heap].idx = i;
        if(min_swap_idx_heap>1 && min_heap[min_swap_idx_heap].val<min_heap[min_swap_idx_heap>>1].val){
            min_heap_up(min_swap_idx_heap, min_heap, min_idx2heap);
        }else{
            min_heap_down(min_swap_idx_heap, min_heap, size, min_idx2heap);
        }
        int max_swap_idx_heap = max_idx2heap[k+i];
        max_idx2heap[k+i] = 0;
        max_idx2heap[i] = max_swap_idx_heap;
        max_heap[max_swap_idx_heap].val = arr[i];
        max_heap[max_swap_idx_heap].idx = i;
        if(max_swap_idx_heap>1 && max_heap[max_swap_idx_heap].val>max_heap[max_swap_idx_heap>>1].val){
            max_heap_up(max_swap_idx_heap, max_heap, max_idx2heap);
        }else{
            max_heap_down(max_swap_idx_heap, max_heap, size, max_idx2heap);
        }
        int tmp_ans = max_heap[1].val-min_heap[1].val;
        if(tmp_ans < ans){
            ans = tmp_ans;
        }
    }
    ////////////
    // printf("max_heap:\n");
    // for(int i=1; i<=size; ++i){
    //     printf("%d %d\n", max_heap[i].idx, max_heap[i].val);
    // }
    // printf("max_idx2heap:\n");
    // for(int i=1; i<=n; ++i){
    //     printf("%d ", max_idx2heap[i]);
    // }
    // printf("\n");
    // printf("min_heap:\n");
    // for(int i=1; i<=size; ++i){
    //     printf("%d %d\n", min_heap[i].idx, min_heap[i].val);
    // }
    // printf("min_idx2heap:\n");
    // for(int i=1; i<=n; ++i){
    //     printf("%d ", min_idx2heap[i]);
    // }
    // printf("\n");
    ///////////
    printf("%d", ans);

    return 0;
}

void max_heap_up(int p, vector<node>& heap, vector<int>& idx2heap){
    while(p>1 && heap[p].val>heap[p>>1].val){
        swap(idx2heap[heap[p].idx], idx2heap[heap[p>>1].idx]);
        swap(heap[p], heap[p>>1]);
        p >>= 1;
    }
    return;
}

void max_heap_down(int p, vector<node>& heap, int size, vector<int>& idx2heap){
    int s = p<<1;
    while(s <= size){
        if(s<size && heap[s+1].val>heap[s].val){
            s++;
        }
        if(heap[s].val > heap[p].val){
            swap(idx2heap[heap[p].idx], idx2heap[heap[s].idx]);
            swap(heap[s], heap[p]);
            p = s;
            s = p<<1;
        }else{
            break;
        }
    }
    return;
}

void min_heap_up(int p, vector<node>& heap, vector<int>& idx2heap){
    while(p>1 && heap[p].val<heap[p>>1].val){
        swap(idx2heap[heap[p].idx], idx2heap[heap[p>>1].idx]);
        swap(heap[p], heap[p>>1]);
        p >>= 1;
    }
    return;
}

void min_heap_down(int p, vector<node>& heap, int size, vector<int>& idx2heap){
    int s = p<<1;
    while(s <= size){
        if(s<size && heap[s+1].val<heap[s].val){
            s++;
        }
        if(heap[s].val < heap[p].val){
            swap(idx2heap[heap[p].idx], idx2heap[heap[s].idx]);
            swap(heap[s], heap[p]);
            p = s;
            s = p<<1;
        }else{
            break;
        }
    }
    return;
}
