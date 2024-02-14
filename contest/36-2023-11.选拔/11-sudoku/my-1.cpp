#include <bits/stdc++.h>

using namespace std;

int N, ans_cnt;

void print_exit(const vector<int> &a) {
    ans_cnt ++;
    for (int i = 0; i < N; i ++) {
        for (int j = 0; j < N; j ++) {
            printf("%d%c", a[i * N + j] + 1, j + 1 < N ? ' ' : '\n');
        }
    }
    fprintf(stderr, "clock=%d\n", clock());
    // exit(0);
}

bool set_value(vector<int> &a, vector<int> &pr, vector<int> &pc, int x, int y, int i) {
    int pos = x * N + y;
    if (a[pos] == i) return 1;
    if (a[pos] != -1 || pr[x * N + i] != -1 || pc[y * N + i] != -1) return 0;
    a[pos] = i, pr[x * N + i] = y, pc[y * N + i] = x;
    if (y && y <= N - 2 && a[pos - 1] != -1) {
        if (!set_value(a, pr, pc, a[pos - 1], a[pos], x)) return 0;
    }
    if (y <= N - 3 && a[pos + 1] != -1) {
        if (!set_value(a, pr, pc, a[pos], a[pos + 1], x)) return 0;
    }
    if (y && y <= N - 2 && a[pos - 1] == -1 && pc[i * N + x] != -1) {
        if (!set_value(a, pr, pc, x, y - 1, pc[i * N + x])) return 0;
    }
    if (y <= N - 3 && a[pos + 1] == -1 && pr[i * N + x] != -1) {
        if (!set_value(a, pr, pc, x, y + 1, pr[i * N + x])) return 0;
    }
    if (pr[i * N + x] != -1 && pr[i * N + x] <= N - 3) {
        if (!set_value(a, pr, pc, i, pr[i * N + x] + 1, y)) return 0;
    } else if (pr[i * N + y] != -1 && pr[i * N + y] && pr[i * N + x] <= N - 2) {
        if (!set_value(a, pr, pc, i, pr[i * N + y] - 1, x)) return 0;
    }
    return 1;
}

void get_next(const vector<int> &a, int &nx, int &ny) {
    for (int y = ny - 1; y >= 0; y --) {
        if (a[nx * N + y] == -1) return (void)(ny = y);
    }
    for (int y = ny + 1; y < N; y ++) {
        if (a[nx * N + y] == -1) return (void)(ny = y);
    }
    nx --, ny = 0;
    if (nx < 0) return;
    for (int y = 0; y < N; y ++) {
        if (a[nx * N + y] == -1) continue;
        if (y > 0 && a[nx * N + y - 1] == -1) return (void)(ny = y - 1);
        if (y + 1 < N && a[nx * N + y + 1] == -1) return (void)(ny = y + 1);
    }
}

void dfs(int x, int y, const vector<int> &a, const vector<int> &pr, const vector<int> &pc) {
    if (x < 0) return print_exit(a);
    int nx, ny;
    if (a[x * N + y] != -1) {
        get_next(a, nx = x, ny = y);
        dfs(nx, ny, a, pr, pc);
    } else {
        for (int i = 0; i < N; i ++) {
            if (pr[x * N + i] != -1) continue;
            if (pc[y * N + i] != -1) continue;
            vector<int> a_ = a, pr_ = pr, pc_ = pc;
            if (set_value(a_, pr_, pc_, x, y, i)) {
                get_next(a, nx = x, ny = y);
                dfs(nx, ny, a_, pr_, pc_);
            }
        }
    }
}

int main() {
    scanf("%d", &N);
    vector<int> a(N * N, -1), pr(N * N, -1), pc(N * N, -1);
    for (int x = 0; x < N - 2; x ++) {
        set_value(a, pr, pc, x, x + 1, N - 1);
    }
    for (int x = 0; x < N; x ++) {
        for (int y = 0, t; y < N; y ++) {
            scanf("%d", &t);
            set_value(a, pr, pc, x, y, t - 1);
        }
    }
    dfs(N - 1, 0, a, pr, pc);
    if (ans_cnt != 1) {
        fprintf(stderr,  "ERROR: ans_cnt=%d\n", ans_cnt);
    }
    return 0;
}