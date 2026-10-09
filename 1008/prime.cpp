#include <cstdio>
#include <iostream>
#include <algorithm>
#include <vector>
#include <cstdlib>
#include <ctime>
using namespace std;

using u64 = unsigned long long;
u64 mul_mod(u64 a, u64 b, u64 m);
u64 qpow(u64 a, u64 b, u64 m);
u64 random_base(u64 n);
bool is_prime(u64 n);

int main(){
    srand(time(0));
    int T;
    scanf("%d", &T);
    for(int i=0; i<T; ++i){
        u64 n;
        scanf("%llu", &n);
        puts(is_prime(n) ? "Yes" : "No");
    }
    return 0;
}

u64 mul_mod(u64 a, u64 b, u64 m){
    return (u64)((__uint128_t)a*b%m);
}

u64 qpow(u64 a, u64 b, u64 m){
    u64 result = 1;
    a %= m;
    while(b > 0){
        if(b&1){
            result = mul_mod(result, a, m);
        }
        a = mul_mod(a, a, m);
        b >>= 1;
    }
    return result;
}

u64 random_base(u64 n){
    u64 range = n-1;
    u64 limit = (1ULL<<60)/range*range;
    u64 a;
    do{
        a = 0;
        for(int i=0; i<4; ++i){
            a = a*32768+rand()%32768;
        }
    }while(a >= limit);
    // 每次15位，拼一个60位
    return a%range+1;
}

bool is_prime(u64 n){
    if(n < 2){
        return false;
    }
    const u64 small_primes[] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37};
    for(u64 p : small_primes){
        if(n%p == 0){
            return n==p;
        }
    }

    u64 m = n-1;
    int r = 0;
    while((m&1) == 0){
        m >>= 1;
        ++r;
    }

    const int rounds = 20;
    for(int round=0; round<rounds; ++round){
        u64 a = random_base(n);
        u64 x = qpow(a, m, n);
        if(x==1 || x==n-1){
            continue;
        }

        bool passed = 0;
        for(int i=1; i<r; ++i){
            x = mul_mod(x, x, n);
            if(x == n-1){
                passed = 1;
                break;
            }
            if(x == 1){
                return 0;
            }
        }
        if(!passed){
            return 0;
        }
    }
    return 1;
}
