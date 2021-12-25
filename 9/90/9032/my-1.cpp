#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;
const int INF32 = 1e9 + 10;

int T, N, K;
int x[MAX_N], y[MAX_N];
int l[MAX_N];
int f[MAX_N][2];
deque<int> q0, q1, q2, q3;

int main() {
    scanf("%d%d%d", &T, &N, &K);
    for (int i = 1; i <= N; i ++) {
        scanf("%d%d", &x[i], &y[i]);
    }
    x[0] = -INF32, x[N + 1] = INF32 * 2;
    for (int i = 1; i <= N + 1; i ++) {
        l[i] = x[i] - x[i - 1] > K ? i : l[i - 2];
        // printf("i=%d, x=%d, y=%d, l=%d\n", i, x[i], y[i], l[i]);
    }
    if (T == 1) {
        f[0][0] = 0, f[0][1] = INF32;
        for (int i = 1, j = 0; i <= N + 1; i ++) {
            for (; x[i] - x[j] > K; j ++) {
                if (~j & 1) {
                    for (; q0.size() && f[q0.back()][0] >= f[j][0]; q0.pop_back());
                    q0.push_back(j);
                    for (; q1.size() && f[q1.back()][1] >= f[j][1]; q1.pop_back());
                    q1.push_back(j);
                } else {
                    for (; q2.size() && f[q2.back()][0] >= f[j][0]; q2.pop_back());
                    q2.push_back(j);
                    for (; q3.size() && f[q3.back()][1] >= f[j][1]; q3.pop_back());
                    q3.push_back(j);
                }
            }
            f[i][0] = INF32;
            if (~i & 1) {
                for (; q2.size() && q2.front() < l[i - 1]; q2.pop_front());
                if (q2.size()) f[i][0] = min(f[i][0], f[q2.front()][0] + y[i]);
                for (; q1.size() && q1.front() <= l[i - 1]; q1.pop_front());
                if (q1.size()) f[i][0] = min(f[i][0], f[q1.front()][1] + y[i]);
            } else {
                for (; q0.size() && q0.front() < l[i - 1]; q0.pop_front());
                if (q0.size()) f[i][0] = min(f[i][0], f[q0.front()][0] + y[i]);
                for (; q3.size() && q3.front() <= l[i - 1]; q3.pop_front());
                if (q3.size()) f[i][0] = min(f[i][0], f[q3.front()][1] + y[i]);
            }
            f[i][1] = INF32;
            if (x[i + 1] - x[i - 1] > K) {
                ;
            } else if (~i & 1) {
                for (; q0.size() && q0.front() < l[i]; q0.pop_front());
                if (q0.size()) f[i][1] = min(f[i][1], f[q0.front()][0] + y[i]);
                for (; q3.size() && q3.front() <= l[i]; q3.pop_front());
                if (q3.size()) f[i][1] = min(f[i][1], f[q3.front()][1] + y[i]);
            } else {
                for (; q2.size() && q2.front() < l[i]; q2.pop_front());
                if (q2.size()) f[i][1] = min(f[i][1], f[q2.front()][0] + y[i]);
                for (; q1.size() && q1.front() <= l[i]; q1.pop_front());
                if (q1.size()) f[i][1] = min(f[i][1], f[q1.front()][1] + y[i]);
            }
            // printf("i=%d, j=%d, f[i]=%d,%d\n", i, j, f[i][0], f[i][1]);
            // printf("q0=");
            // for (int k: q0) printf("(%d,%d)", k, f[k][0]);
            // printf("\n");
            // printf("q1=");
            // for (int k: q1) printf("(%d,%d)", k, f[k][1]);
            // printf("\n");
            // printf("q2=");
            // for (int k: q2) printf("(%d,%d)", k, f[k][0]);
            // printf("\n");
            // printf("q3=");
            // for (int k: q3) printf("(%d,%d)", k, f[k][1]);
            // printf("\n");
        }
        printf("%d\n", f[N + 1][0]);
    } else if (T == 2) {
        f[0][0] = 0, f[0][1] = -INF32;
        for (int i = 1, j = 0; i <= N + 1; i ++) {
            for (; x[i] - x[j] > K; j ++) {
                if (~j & 1) {
                    for (; q0.size() && f[q0.back()][0] <= f[j][0]; q0.pop_back());
                    q0.push_back(j);
                    for (; q1.size() && f[q1.back()][1] <= f[j][1]; q1.pop_back());
                    q1.push_back(j);
                } else {
                    for (; q2.size() && f[q2.back()][0] <= f[j][0]; q2.pop_back());
                    q2.push_back(j);
                    for (; q3.size() && f[q3.back()][1] <= f[j][1]; q3.pop_back());
                    q3.push_back(j);
                }
            }
            f[i][0] = -INF32;
            if (~i & 1) {
                for (; q2.size() && q2.front() < l[i - 1]; q2.pop_front());
                if (q2.size()) f[i][0] = max(f[i][0], f[q2.front()][0] + y[i]);
                for (; q1.size() && q1.front() <= l[i - 1]; q1.pop_front());
                if (q1.size()) f[i][0] = max(f[i][0], f[q1.front()][1] + y[i]);
            } else {
                for (; q0.size() && q0.front() < l[i - 1]; q0.pop_front());
                if (q0.size()) f[i][0] = max(f[i][0], f[q0.front()][0] + y[i]);
                for (; q3.size() && q3.front() <= l[i - 1]; q3.pop_front());
                if (q3.size()) f[i][0] = max(f[i][0], f[q3.front()][1] + y[i]);
            }
            f[i][1] = -INF32;
            if (x[i + 1] - x[i - 1] > K) {
                ;
            } else if (~i & 1) {
                for (; q0.size() && q0.front() < l[i]; q0.pop_front());
                if (q0.size()) f[i][1] = max(f[i][1], f[q0.front()][0] + y[i]);
                for (; q3.size() && q3.front() <= l[i]; q3.pop_front());
                if (q3.size()) f[i][1] = max(f[i][1], f[q3.front()][1] + y[i]);
            } else {
                for (; q2.size() && q2.front() < l[i]; q2.pop_front());
                if (q2.size()) f[i][1] = max(f[i][1], f[q2.front()][0] + y[i]);
                for (; q1.size() && q1.front() <= l[i]; q1.pop_front());
                if (q1.size()) f[i][1] = max(f[i][1], f[q1.front()][1] + y[i]);
            }
        }
        printf("%d\n", f[N + 1][0]);
    }
    return 0;
}