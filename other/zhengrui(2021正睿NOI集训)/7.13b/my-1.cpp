#include <bits/stdc++.h>

using namespace std;

const int BUFFER_SIZE = 1 << 20;
char rb[BUFFER_SIZE], *rp = rb, *rt = rb;
inline char read_char() {
    return rp == rt ? (rt = rb + fread(rb, 1, BUFFER_SIZE, stdin), rp = rb, *rp ++) : *rp ++;
}
inline int read_int() {
    int x = 0;
    char ch = read_char(), flag = 0;
    while (ch != '-' && (ch < '0' || ch > '9')) {
        ch = read_char();
    }
    if (ch == '-') {
        flag = 1;
        ch = read_char();
    }
    for (x = 0; ch >= '0' && ch <= '9'; ch = read_char()) {
        x = x * 10 + (ch - '0');
    }
    return flag ? -x : x;
}

typedef long long i64;
const int MAX_N = 200000 + 5;

int N, Q;
int a[MAX_N];
i64 lastans;
namespace subtask1 {
    const int MAX_N_ = 5000 + 5;
    i64 f[MAX_N_][MAX_N_];
    void main() {
        for (int i = N; i >= 1; i --) {
            i64 *f0 = f[i], *f1 = f[i + 1], *f2 = f[i + 2];
            for (int j = 1; j << 1 <= N - i + 2; j ++) {
                f0[j] = max(f1[j], f2[j - 1] + a[i]);
            }
        }
        for (int i = 1; i <= Q; i ++) {
            int p = read_int(), c = read_int();
            // p = (p + lastans) % N + 1;
            // c = (c + lastans) % N + 1;
            lastans = f[p][c];
            printf("%lld%c", lastans, i < Q ? '\n' : '\n');
        }
    }
}
namespace subtask2 {
    const i64 INF64 = 1e18;
    i64 b[MAX_N], ans[MAX_N];
    int bl[MAX_N], br[MAX_N];
    void main() {
        priority_queue<pair<i64,int> > pq;
        for (int i = 1; i <= N; i ++) {
            b[i] = a[i], bl[i] = i - 1, br[i] = i + 1;
            pq.push(make_pair(b[i], i));
        }
        for (int i = 1; i << 1 <= N + 1;) {
            pair<i64,int> t = pq.top();
            pq.pop();
            if (t.first != b[t.second]) continue;
            ans[i] = ans[i - 1] + t.first, i ++;
            // printf("i=%d, b[%d]=%lld\n", i, t.second, t.first);
            int j = t.second;
            b[j] = b[bl[j]] + b[br[j]] - b[j];
            b[bl[j]] = b[br[j]] = -INF64;
            if (1 <= bl[j] && br[j] <= N) {
                br[bl[j] = bl[bl[j]]] = j;
                bl[br[j] = br[br[j]]] = j;
                pq.push(make_pair(b[j], j));
            }
        }
        for (int i = 1; i <= Q; i ++) {
            int p = read_int(), c = read_int();
            // p = (p + lastans) % N + 1;
            // c = (c + lastans) % N + 1;
            lastans = ans[c];
            printf("%lld%c", lastans, i < Q ? '\n' : '\n');
        }
    }
}

int main() {
    N = read_int(), Q = read_int();
    for (int i = 1; i <= N; i ++) {
        a[i] = read_int();
    }
    if (N <= 5000 && 0) {
        subtask1::main();
    } else {
        subtask2::main();
    }
    return 0;
}