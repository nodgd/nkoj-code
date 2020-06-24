#include <bits/stdc++.h>

using namespace std;

typedef long long i64;
typedef pair<i64,i64> p64;

const int MAX_LEN = 30 + 5;
const i64 P0 = 1000000000039ll;
const i64 P1 = 1000000000303ll;
const int B0 = 97;
const int B1 = 101;

int N, M;
set<p64> h;

// void init_hash() {
//     auto is_prime = [] (i64 p) {
//         if (p < 2 || p > 2 && (~p & 1)) {
//             return false;
//         }
//         for (int i = 3; 1ll * i * i <= p; i ++) {
//             if (p % i == 0) {
//                 return false;
//             }
//         }
//         return true;
//     };
//     for (P0 = 1e12; !is_prime(P0); P0 ++);
//     for (P1 = P0 + 233; !is_prime(P1); P1 ++);
//     printf("%lld %lld\n", P0, P1);
// }

p64 read_and_hash() {
    static char s[MAX_LEN];
    scanf("%s", s + 1);
    int len = strlen(s + 1);
    p64 x(0, 0);
    for (int i = 1; i <= len; i ++) {
        x.first = (x.first * B0 + (s[i] - 'a' + 1)) % P0;
        x.second = (x.second + B1 + (s[i] - 'a' + 1)) % P1;
    }
    return x;
}

int main() {
    // init_hash();
    scanf("%d%d", &N, &M);
    for (int i = 1; i <= N; i ++) {
        p64 x = read_and_hash();
        h.insert(x);
    }
    for (int i = 1; i <= M; i ++) {
        p64 x = read_and_hash();
        if (h.count(x)) {
            printf("NO\n");
        } else {
            h.insert(x);
            printf("YES\n");
        }
    }
}