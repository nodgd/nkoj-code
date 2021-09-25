#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>
#include <queue>

using namespace std;

void judge_exit(int sco) {
    printf("%d\n", sco);
    exit(0);
}

typedef long long i64;
const int BUFFER_SIZE = 1 << 20;
char rb[BUFFER_SIZE], *rp = rb, *rt = rb;
inline char read_char() {
    if (rp == rt) {
        rt = rb + fread(rb, 1, BUFFER_SIZE, stdin);
        rp = rb;
        if (rp == rt) {
            judge_exit(0);
        }
    }
    return *rp ++;
}
inline i64 read_int() {
    i64 x = 0;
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

const int MAX_N = 1500 + 5;

int N, M, K;
int a[MAX_N][MAX_N];
long long Ans, S;
int vis[MAX_N];
int c[MAX_N][MAX_N], cn[MAX_N];

struct Node {
    int i, j, v;
    Node() {}
    Node(int i_, int j_, int v_) : i(i_), j(j_), v(v_) {}
    bool operator < (const Node &t) const {
        return v < t.v;
    }
};
priority_queue<Node> pq;

void solve() {
    for (int i = 0; i < N; i ++) {
        for (int j = 0; j < K; j ++) {
            Ans -= a[i][j];
        }
        pq.push(Node(i, K - 1, a[i][K - 1] + a[i][M - 1]));
    }
    for (int i = 0; i < N * K >> 1; i ++) {
        Node t = pq.top();
        pq.pop();
        Ans += t.v;
        if (t.j --) {
            pq.push(Node(t.i, t.j, a[t.i][t.j] + a[t.i][M - K + t.j]));
        }
    }
}

int main() {
    freopen("input.txt", "r", stdin);
    N = read_int(), M = read_int(), K = read_int();
    for (int i = 0; i < N; i ++) {
        for (int j = 0; j < M; j ++) {
            a[i][j] = read_int();
        }
    }
    fclose(stdin);

    solve();

    freopen("output.txt", "r", stdin);
    S = read_int();
    if (S != Ans) judge_exit(0);
    for (int i = 0; i < N; i ++) {
        for (int j = 0; j < M; j ++) {
            int t = read_int();
            if (t < -1 || t >= K) {
                judge_exit(0);
            }
            if (t >= 0) {
                if (vis[t] == i + 1) {
                    judge_exit(0);
                }
                vis[t] = i + 1;
                c[t][cn[t] ++] = a[i][j];
            }
        }
    }
    fclose(stdin);
    
    long long S_ = 0;
    for (int i = 0; i < K; i ++) {
        if (cn[i] != N) {
            judge_exit(0);
        }
        nth_element(c[i], c[i] + (N >> 1), c[i] + N);
        for (int l = 0, r = N - 1; l < r; l ++, r --) {
            S_ += c[i][r] - c[i][l];
        }
    }
    if (S != S_) judge_exit(0);
    judge_exit(1);
    return 0;
}