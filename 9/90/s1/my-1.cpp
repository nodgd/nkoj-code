#include <bits/stdc++.h>

using namespace std;

typedef long long i64;
const int MAX_N = 200000 + 5;

int K, M, N, C;
pair<int,int> a[MAX_N];
i64 sa[MAX_N];
int b[MAX_N];
i64 c[MAX_N << 1];


int main() {
    scanf("%d%d%d", &K, &M, &N);
    for (int i = 1; i <= K; i ++) {
        scanf("%d%d", &a[i].first, &a[i].second);
    }
    sort(a + 1, a + 1 + K);
    for (int i = 1; i <= K; i ++) {
        sa[i] = sa[i - 1] + a[i].second;
    }
    for (int i = 1; i <= M; i ++) {
        scanf("%d", &b[i]);
    }
    sort(b + 1, b + 1 + M);

    auto get_half = [] (int l, int r, i64 d) -> i64 {
        i64 res = 0;
        for (int i = l, j = l; i <= r; i ++) {
            for (; a[i].first - a[j].first >= d; j ++);
            res = max(res, sa[i] - sa[j - 1]);
        }
        return res;
    };
    for (int i = 0; i <= M; i ++) {
        int jl = i == 0 ? 1 : lower_bound(a + 1, a + 1 + K, make_pair(b[i], 0)) - a;
        int jr = i == M ? K : lower_bound(a + 1, a + 1 + K, make_pair(b[i + 1], 0)) - a - 1;
        if (jl <= jr) {
            i64 y = sa[jr] - sa[jl - 1];
            i64 x = i == 0 || i == M ? y : get_half(jl, jr, b[i + 1] - b[i] + 1 >> 1);
            // printf("i=%d, x=%lld, y=%lld\n", i, x, y);
            c[++ C] = x;
            c[++ C] = y - x;
        }
    }
    sort(c + 1, c + 1 + C, greater<i64>());
    for (int i = 1; i <= N; i ++) {
        c[0] += c[i];
    }
    printf("%lld\n", c[0]);
    return 0;
}