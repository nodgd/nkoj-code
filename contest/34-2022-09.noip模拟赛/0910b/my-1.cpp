#include <bits/stdc++.h>

using namespace std;

const int MAX_N = 100000 + 5;
const int MAX_M = 2048 + 5;

int N, M_, S_, cnt;
int dis[MAX_N], state[MAX_N];
int M, opt[MAX_M];
vector<int> opx[MAX_M];

void print_op12(int o, vector<int> &x) {
    int k = x.size();
    if (!k) return;
    for (int y: x) state[y] ^= 1;
    cnt += o == 1 ? k : -k;
    opt[++ M] = o;
    opx[M].swap(x);
}
void print_op3(int t) {
    if (!cnt) return;
    opt[++ M] = 3;
    opx[M].push_back(t);
}
void print_all() {
    printf("%d\n", M);
    for (int i = 1; i <= M; i ++) {
        printf("%d ", opt[i]);
        if (opt[i] < 3) {
            int k = opx[i].size();
            printf("%d", k);
            for (int x: opx[i]) {
                printf(" %d", x);
            }
            printf("\n");
        } else {
            printf("%d\n", opx[i][0]);
        }
    }
}

void solve_log2() {
    vector<int> a, b;
    for (int t = 1; t < N; t <<= 1) {
        for (int i = 0; i < N; i ++) {
            if ((dis[i] & t) && !state[i]) a.push_back(i);
            if ((~dis[i] & t) && state[i]) b.push_back(i);
        }
        print_op12(1, a);
        print_op12(2, b);
        print_op3(t);
    }
    for (int i = 0; i < N; i ++) {
        if (state[i]) b.push_back(i);
    }
    print_op12(2, b);
}
void solve_sqrt() {
    vector<int> a[333], b[333];
    int m = ceil(sqrt(N));
    for (int i = 0; i < N; i ++) {
        if (!dis[i]) continue;
        a[dis[i] / m].push_back(i);
        b[dis[i] % m].push_back(i);
    }
    for (int i = m - 1; i >= 0; i --) {
        print_op12(1, a[i]);
        if (i) print_op3(m);
    }
    for (int i = 0; i < m; i ++) {
        if (i) print_op3(1);
        print_op12(2, b[i]);
    }
}

int main() {
    scanf("%d%d%d", &N, &M_, &S_);
    for (int i = 0, x; i < N; i ++) {
        scanf("%d", &x);
        dis[x] = (x - i + N) % N;
    }
    if (S_ == N * 2) {
        solve_sqrt();
    } else {
        solve_log2();
    }
    return 0;
}