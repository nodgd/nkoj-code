#include <bits/stdc++.h>

using namespace std;

typedef long long i64;
typedef __int128_t i128;
const int MAX_N = 100000 + 5;

int N;
i64 A, B, C, P;
int p[MAX_N], pos[MAX_N], f[MAX_N];

i64 power_mod(i64 a, i64 b) {
    i64 c = 1;
    for (; b; b >>= 1) {
        if (b & 1) c = (i128)c * a % P;
        a = (i128)a * a % P;
    }
    return c;
}

int main() {
    scanf("%d", &N);
    for (int i = 1; i <= N; i ++) {
        scanf("%d", &p[i]);
        pos[p[i]] = i;
    }
    scanf("%lld%lld%lld", &A, &B, &P);
    for (int i = N; i >= 1; i --) {
        int j = pos[i];
        f[i] = j - 1;
        swap(p[i], p[j]);
        swap(pos[p[i]], pos[p[j]]);
    }
    C = (i128)B * power_mod(A - 1, P - 2) % P;
    

    

    

}