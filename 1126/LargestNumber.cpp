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

bool cmp(const string& a, const string& b);

int main(){
    int n;
    scanf("%d", &n);
    vector<string> str;
    for(int i=1; i<=n; ++i){
        int num;
        scanf("%d", &num);
        string s = to_string(num);
        str.push_back(s);
    }
    sort(str.begin(), str.end(), cmp);
    for(int i=0; i<str.size(); ++i){
        cout << str[i];
    }

    return 0;
}

bool cmp(const string& a, const string& b){
    return a+b>b+a;
}