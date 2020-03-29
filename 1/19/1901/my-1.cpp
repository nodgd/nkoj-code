#include <bits/stdc++.h>

using namespace std;

typedef __uint128_t u128;

const int MAX_N = 100 + 5;

int K, N, T;
map<string, int> id;
u128 f0, ft;
struct Matrix {
    u128 x[MAX_N];
    Matrix() {
        memset(this, 0, sizeof(*this));
    }
    void operator *= (const Matrix &b) {
        Matrix c;
        for (int i = 0; i < N; i ++) {
            for (int k = 0; k < N; k ++) {
                c.x[i] ^= (x[i] >> k & 1) * b.x[k];
            }
        }
        *this = c;
    }
    void power(int b) {
        Matrix c;
        for (int i = 0; i < N; i ++) {
            c.x[i] |= (u128)1 << i;
        }
        while (b) {
            if (b & 1) {
                c *= *this;
            }
            *this *= *this;
            b >>= 1;
        }
        *this = c;
    }
};

int main() {
    cin >> K;
    while (K --) {
        cin >> N >> T;
        Matrix a;
        f0 = ft = 0;
        for (int i = 1; i <= N; i ++) {
            string name;
            cin >> name;
            if (!id.count(name)) {
                id[name] = id.size();
            }
            int j = id[name], x, c;
            cin >> x >> c;
            f0 |= (u128)(x & 1) << j;
            while (c --) {
                cin >> name;
                if (!id.count(name)) {
                    id[name] = id.size();
                }
                int k = id[name];
                a.x[j] |= (u128)1 << k;
            }
            a.x[j] ^= (u128)1 << j;
        }
        id.clear();
        a.power(T - 1);
        for (int k = 0; k < N; k ++) {
            ft ^= (f0 >> k & 1) * a.x[k];
        }
        int ans = __builtin_popcountll(ft) + __builtin_popcountll(ft >> 64);
        printf("%d\n", ans);
    }
    return 0;
}