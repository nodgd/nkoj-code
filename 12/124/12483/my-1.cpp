#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;
const int P = 998244353;

int T, N, M, K, n, head;
int a[MAX_N], b[MAX_N], d[MAX_N];

void run(int k) {
    if (++ K >= 10) return;
    d[1] = 0;
    d[head] = a[k] - a[k - 1];
    int l = 1, r = N;
    for (int i = head + 1; i <= n; i ++) {
        for (; l == k || l == k - 1; l ++);
        for (; r == k || r == k - 1; r --);
        d[i] = a[l] - a[r];
        l ++, r --;
    }
    // printf("k=(%d-%d), d=", a[k], a[k - 1]);
    // for (int i = 1; i <= n; i ++) {
    //     printf("%d,", d[i]);
    // }
    // printf("\n");
    for (int i = n; i > 1; i --) {
        if (d[i] < 0) {
            d[i - 1] --;
            d[i] += M;
        }
    }
    // printf("k=(%d-%d), d=", a[k], a[k - 1]);
    // for (int i = 1; i <= n; i ++) {
    //     printf("%d,", d[i]);
    // }
    // printf("\n");

    bool flag = 0;
    for (int i = 1; i <= n; i ++) {
        if (b[i] != d[i]) {
            flag = b[i] > d[i];
            break;
        }
    }
    if (flag) {
        // printf("flag=%d\n", flag);
        for (int i = 1; i <= n; i ++) {
            b[i] = d[i];
        }
    }
}

void run_even() {
    int md = M + 1;
    for (int i = 2; i <= N; i ++) {
        md = min(md, a[i] - a[i - 1]);
    }
    if (a[n + 1] - a[n] == md) run(n + 1);
    for (int i = n; i > 1; i --) {
        int j = N - i + 1;
        if (a[i] - a[i - 1] == md) run(i);
        if (a[j + 1] - a[j] == md) run(j + 1);
    }
}

int main() {
    for (scanf("%d", &T); T --; ) {
        scanf("%d%d", &N, &M);
        for (int i = 1; i <= N; i ++) {
            scanf("%d", &a[i]);
        }
        a[0] = 0;
        K = 0;
        head = 1;
        sort(a + 1, a + 1 + N);

        n = N + 1 >> 1;
        for (int i = 1; i <= n; i ++) {
            b[i] = M;
        }
        if (N % 2 == 0) {
            run_even();
        } else {
            if (a[1]) {
                run(1);
            } else {
                swap(a[1], a[2]);
                run(1);
                a[2] = a[N --];
                sort(a + 1, a + 1 + N);
                head = 2;
                // for (int i = 1; i <= N; i ++) printf("%d,", a[i]);
                // printf("=a\n");
                run_even();
            }
        }
        int ans = 0;
        for (int i = 1; i <= n; i ++) {
            ans = (1ll * ans * M + b[i]) % P;
            // printf("b[%d]=%d, ans=%d\n", i, b[i], ans);
        }
        printf("%d\n", ans);
    }
    return 0;
}