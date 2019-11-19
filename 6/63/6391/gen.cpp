#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 10000000 + 5;
typedef long long i64;
typedef __int128_t i128;

int rs[MAX_N];
i128 F = 10000000;

i64 rand64() {
    i64 t;
    for (int i = 1; i <= 7; i ++) {
        t = t << 14 ^ rand();
    }
    t = t & ~0ull >> 1;
    return t;
}

auto gen() {
    // i128 KM = 50, K, M;
    // if (rand() & 1) {
    //     M = 2;
    //     do {
    //         K = KM - rand64() % (KM / 2);
    //         i128 k = K;
    //         K = 0;
    //         for (i128 i = 0; i < k; i ++) {
    //             if (i * i % k == M) {
    //                 K = k;
    //                 break;
    //             }
    //         }
    //     } while (!K);
    // } else {
    //     K = KM - rand64() % (KM / 10);
    //     M = K;
    // }
    i128 K = 47, M;
    M = rand64() % F + 2;
    M -= M % K;

    i128 m, s, M_;
    while (true) {
        m = M;
        while (m > 0 && (M * M - (m - 1) * (m - 1)) % K != 0) {
            m --;
        }
        if (m * m > F * 0.9) {
            break;
        }
        i128 x = M * M;
        i128 y = max((x - F) / K, (i128)0);
        x -= y * K;
        while (x > F) x -= K;
        s = (x - m * m) / K;
        M_ = x - rand64() % (s + 1) * K;
        printf("M=%lld%018lld, M_=%lld%018lld\n", (i64)(M / F), (i64)(M % F), (i64)(M_ / F), (i64)(M_ % F));
        M = M_;
    }
    return make_pair(K, M);
}

i64 check(i64 K, i64 M) {
    i64 n = 0;
    while (true) {
        i64 t = ceil(sqrt(M)) + 0.5;
        bool ok = false;
        for (i64 dt = 0; dt < K; dt ++) {
            if (((t + dt) * (t + dt) - M) % K == 0) {
                t = t + dt;
                ok = true;
                break;
            }
        }
        if (!ok) {
            printf("M=%lld,t=...\n", M, t);
            i64 st = (F - M) / K;
            i64 m = M + rand64() % (st + 1) * K;
            return m;
        }
        i64 st = (t * t - M) / K;
        if (rand() % 10 <= st && rand() % 5 == 0) {
            i64 m = M + rand64() % (st + 1) * K;
            return m;
        }
        n += (t * t - M) / K + 1;
        printf("m=%lld,t=%lld\n", M, t);
        M = t;
    }
    return n;
}

int main() {
    srand(time(0));
    i64 K, M;
    do {
        auto res = gen();
        K = res.first;
        M = res.second;
        assert(K == res.first && M == res.second);
        printf("\n");
    } while (M < F * 0.1);
    i64 m = check(K, M);
    FILE* f = fopen("datax.in", "w");
    fprintf(f, "%lld %lld %lld\n", M, K, m);
    fclose(f);
    return 0;
}