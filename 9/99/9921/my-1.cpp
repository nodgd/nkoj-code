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

const int MAX_N = 1000000 + 5;
const int P = 1000000007;

int N, ans;
int al[MAX_N], ar[MAX_N], fath[MAX_N], dis[MAX_N];
int id[MAX_N << 1], gro[MAX_N], s[MAX_N], s_top;

int get_fath(int i) {
    if (fath[i] != i) {
        int fa = get_fath(fath[i]);
        dis[i] ^= dis[fath[i]];
        fath[i] = fa;
    }
    return fath[i];
}
void merge(int x, int y) {
    int fx = get_fath(x), fy = get_fath(y);
    if (fx != fy) {
        fath[fx] = fy;
        dis[fx] = dis[x] ^ dis[y] ^ 1;
    } else if (dis[x] ^ dis[y] ^ 1) {
        printf("0\n"), exit(0);
    }
}

int main() {
    N = read_int();
    for (int i = 1; i <= N; i ++) {
        id[al[i] = read_int()] = i;
        id[ar[i] = read_int()] = i;
        fath[i] = i, dis[i] = 0;
    }
    for (int l = N << 1, i, j; l >= 1; l --) {
        if (al[i = id[l]] != l) continue;
        for (; s_top && ar[j = s[s_top]] < ar[i]; s_top --);
        if (s_top && al[j] < ar[i]) merge(i, j);
        s[++ s_top] = i;
    }
    s_top = 0;
    for (int r = 1, i, j; r <= N << 1; r ++) {
        if (ar[i = id[r]] != r) continue;
        for (; s_top && al[j = s[s_top]] > al[i]; s_top --);
        if (s_top && ar[j] > al[i]) merge(i, j);
        s[++ s_top] = i;
    }
    for (int k = 0; k < 2; k ++) {
        s_top = 0;
        for (int l = 1, i, j; l <= N << 1; l ++) {
            if (al[i = id[l]] != l) continue;
            if (get_fath(i), dis[i] != k) continue;
            for (; s_top && ar[j = s[s_top]] < al[i]; s_top --);
            if (s_top && ar[j] < ar[i]) printf("0\n"), exit(0);
            s[++ s_top] = i;
        }
    }
    for (int i = ans = 1; i <= N; i ++) {
        if (fath[i] == i) ans = ans * 2 % P;
    }
    printf("%d\n", ans);
    return 0;
}