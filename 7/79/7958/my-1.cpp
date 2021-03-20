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

const int MAX_N = 300000 + 5;
const int P = 998244353;
const int inv_2 = P + 1 >> 1;

int N;
int trs[MAX_N], trb[MAX_N];
int f[MAX_N], g0[MAX_N];
string g1[MAX_N];

bool g_cmp(int i, int j, int di = 0) {
    if (g0[i] + di != g0[j]) return g0[i] + di < g0[j];
    int len_i = g1[i].length(), len_j = g1[j].length();
    for (int k = 1; k <= len_i && k <= len_j; k ++) {
        int tmp = g1[i][len_i - k] - g1[j][len_j - k];
        if (tmp) return tmp < 0;
    }
    return len_i < len_j;
}
void g_equ(int i, int j) {
    f[i] = f[j];
    g0[i] = g0[j];
    g1[i].swap(g1[j]);
}
void g_add(int i, int j) {
    f[i] += f[j], f[i] -= f[i] >= P ? P : 0;
    g0[i] += g0[j];
    int len_i = g1[i].length(), len_j = g1[j].length(), ov = 0;
    for (int k = len_i - len_j, t = 0; t < len_j; k ++, t ++) {
        g1[i][k] = g1[i][k] - '0' + g1[j][t] + ov;
        ov = g1[i][k] >= '2', g1[i][k] -= ov * 2;
    }
    g0[i] += ov;
}
void g_upd(int i) {
    f[i] += 2, f[i] -= f[i] >= P ? P : 0;
    f[i] += f[i] & 1 ? P : 0, f[i] >>= 1;
    g1[i].push_back('0' + (g0[i] & 1));
    g0[i] = g0[i] + 2 >> 1;
}

void dp(int u) {
    int sc = 0, s1 = 0, s2 = 0;
    for (int v = trs[u]; v; v = trb[v]) {
        dp(v);
        if (!s1 || g_cmp(s1, v)) s2 = s1, s1 = v;
        else if (!s2 || g_cmp(s2, v)) s2 = v;
    }
    if (!s1) return;
    if (!s2 || g_cmp(s2, s1, 2)) {
        g_equ(u, s1);
    } else {
        if (g1[s1].length() < g1[s2].length()) swap(s1, s2);
        g_equ(u, s1), g_add(u, s2), g_upd(u);
    }
    for (int v = trs[u]; v; v = trb[v]) {
        string().swap(g1[v]);
    }
}

int main() {
    N = read_int();
    for (int i = 2; i <= N; i ++) {
        int fa = read_int();
        trb[i] = trs[fa], trs[fa] = i;
    }
    dp(1);
    printf("%d\n", f[1]);
    return 0;
}