#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 1 << 20 | 5;

int T, N;
bool isp[MAX_N];
int a[MAX_N], l[MAX_N], ok;

void dfs(int i) {
    if (i == N) {
        ok = 1;
        return;
    }
    for (int j = N; l[j] >= 0; j = l[j]) {
        if (!i || isp[a[i - 1] ^ l[j]]) {
            a[i] = l[j];
            l[j] = l[l[j]];
            dfs(i + 1);
            if (ok) return;
            l[j] = a[i];
        }
    }
}

int main() {
    N = 1 << 20;
    for (int i = 2; i <= N; i ++) {
        isp[i] = 1;
    }
    for (int i = 2; i <= N; i ++) {
        if (isp[i]) {
            for (int j = i << 1; j <= N; j += i) {
                isp[j] = 0;
            }
        }
    }

    for (scanf("%d", &T); T --; ) {
        scanf("%d", &N);
        for (int i = 0; i <= N; i ++) {
            l[i] = i - 1;
        }
        ok = 0;
        dfs(0);
        if (!ok) {
            printf("-1\n");
        } else {
            for (int i = 0; i < N; i ++) {
                printf("%d%c", a[i], i + 1 < N ? ' ' : '\n');
            }
        }
    }
    return 0;
}