#include <bits/stdc++.h>

using namespace std;

typedef long long i64;

const int N = 1e9;
const int p[] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29};

int ans_cnt, ans_val;

void check(int K) {
    int cnt = 0;
    for (i64 a = 1, b = sqrt(K) + 0.5; a * a <= K; a ++) {
        for (; a * a + b * b > K; b --);
        if (b > 0 && a * a + b * b == K) {
            cnt ++;
        }
    }
    for (i64 a = 1; a * a < K; a ++) {
        if (K % a == 0) {
            i64 b = K / a;
            if (a + b + 1 & 1) {
                cnt += 2;
            }
        }
    }
    if (cnt > 1000) printf("::: ");
    printf("K=%d cnt=%d\n", K, cnt);
    if (ans_cnt < cnt) {
        ans_cnt = cnt;
        ans_val = K;
    }
}
void dfs(int i, int k) {
    if (i == 10) {
        check(k);
        return;
    }
    for (int t = k; ; t *= p[i]) {
        dfs(i + 1, t);
        if (1ll * t * p[i] > N) break;
    }
}

int main() {
    dfs(0, 1);
    printf("ans_cnt=%d, ans_val=%d\n", ans_cnt, ans_val);
    return 0;
}