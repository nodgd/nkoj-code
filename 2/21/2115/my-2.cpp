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
inline void read_string(char* s) {
    *s = read_char();
    while (*s <= ' ') {
        *s = read_char();
    }
    while (*s > ' ') {
        *++ s = read_char();
    }
}

const int MAX_N = 300000 + 5;
const int INF32 = 999999999;

int N, Q, Lazy;
int E, ey[MAX_N << 1], enext[MAX_N << 1], elast[MAX_N];
int fath[MAX_N], val[MAX_N];

int get_fath(int i) {
    return fath[i] == i ? i : fath[i] = get_fath(fath[i]);
}

void add_edge(int x, int y) {
    ey[++ E] = y;
    enext[E] = elast[x];
    elast[x] = E;
    ey[++ E] = x;
    enext[E] = elast[y];
    elast[y] = E;
}

void operation_U() {
    int i = read_int();
    int j = read_int();
    i = get_fath(i);
    j = get_fath(j);
    if (i != j) {
        add_edge(i, j);
        fath[j] = i;
    }
}

void operation_A1() {
    int i = read_int();
    int v = read_int();
    val[i] += v;
}

void operation_A2() {
    int i = read_int();
    int dv = read_int();
    function<void(int,int)> dfs = [&] (int u, int fa) {
        val[u] += dv;
        for (int j = elast[u]; j; j = enext[j]) {
            if (ey[j] != fa) {
                dfs(ey[j], u);
            }
        }
    };
    dfs(i, 0);
}

void operation_A3() {
    int dv = read_int();
    for (int i = 1; i <= N; i ++) {
        val[i] += dv;
    }
}

void operation_F1() {
    int i = read_int();
    printf("%d\n", val[i]);
}

void operation_F2() {
    int i = read_int();
    int res = -INF32;
    function<void(int,int)> dfs = [&] (int u, int fa) {
        res = max(res, val[u]);
        for (int j = elast[u]; j; j = enext[j]) {
            if (ey[j] != fa) {
                dfs(ey[j], u);
            }
        }
    };
    dfs(i, 0);
    printf("%d\n", res);
}

void operation_F3() {
    int res = -INF32;
    for (int i = 1; i <= N; i ++) {
        res = max(res, val[i]);
    }
    printf("%d\n", res);
}

int main() {
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        val[i] = read_int();
        fath[i] = i;
    }
    Q = read_int();
    while (Q --) {
        char op[5];
        read_string(op);
        // printf("main:: op=%s\n", op);
        if (op[0] == 'U') {
            operation_U();
        } else if (op[0] == 'A' && op[1] == '1') {
            operation_A1();
        } else if (op[0] == 'A' && op[1] == '2') {
            operation_A2();
        } else if (op[0] == 'A' && op[1] == '3') {
            operation_A3();
        } else if (op[0] == 'F' && op[1] == '1') {
            operation_F1();
        } else if (op[0] == 'F' && op[1] == '2') {
            operation_F2();
        } else if (op[0] == 'F' && op[1] == '3') {
            operation_F3();
        }
        for (int i = 1; i <= N; i ++) {
            printf("%d%c", val[i], i < N ? ',' : '\n');
        }
    }
    return 0;
}