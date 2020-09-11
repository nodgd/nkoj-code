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

const int MAX_N = 100000 + 5;

int N, M, B, last_ans;
int fl[MAX_N], f[MAX_N][18], ft[MAX_N][18];

void get_fath(int u) {
    if (fl[u] == -1) {
        return;
    }
    for (int j = fl[u] + 1; ; j ++) {
        int v = f[u][j - 1];
        if (fl[v] < j - 1) {
            get_fath(v);
        }
        f[u][j] = f[v][j - 1];
        ft[u][j] = max(ft[u][j - 1], ft[v][j - 1]);
        if (!f[u][j]) {
            fl[u] = fl[u] < j - 1 ? j - 1 : fl[u];
            break;
        }
    }
}

int main() {
    N = read_int();
    M = read_int();
    B = read_int();
    for (int i = 1; i <= N; i ++) {
        fl[i] = -1;
    }
    for (int i = 1; i <= M; i ++) {
        int op = read_int();
        op = (op + last_ans * B) % 3;
        if (op == 0) {
            int u = read_int();
            int v = read_int();
            u = (u + last_ans * B) % N + 1;
            v = (v + last_ans * B) % N + 1;
            fl[u] = 0;
            f[u][0] = v;
            ft[u][0] = i;
        } else if (op == 1) {   
            int t = read_int();
            int u = read_int();
            int k = read_int();
            t = (t + last_ans * B) % M;
            u = (u + last_ans * B) % N + 1;
            k = (k + last_ans * B) % N;
            get_fath(u);
            for (int j = fl[u]; j >= 0; j --) {
                if ((1 << j) <= k) {
                    if (!f[u][j] || ft[u][j] > t) {
                        u = 0;
                        break;
                    }
                    u = f[u][j];
                    k -= 1 << j;
                }
            }
            u = k == 0 ? u : 0;
            printf("%d\n", u);
            last_ans = u;
        } else {
            int t = read_int();
            int u = read_int();
            int k = 0;
            t = (t + last_ans * B) % M;
            u = (u + last_ans * B) % N + 1;
            get_fath(u);
            for (int j = fl[u]; j >= 0; j --) {
                if (f[u][j] && ft[u][j] <= t) {
                    u = f[u][j];
                    k += 1 << j;
                }
            }
            printf("%d\n", k);
            last_ans = k;
        }
    }
    return 0;
}