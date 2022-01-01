// 线段树存入边，线段树合并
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
const int MAX_M = 600000 + 5;
const int MAX_SEG = 10000000 + 5;

int N, M, K;
int fath[MAX_N], siz[MAX_N];
int root[MAX_N], total;
struct Node {
    int ls, rs, v;
} node[MAX_SEG];
queue<pair<int,int>> q;
long long ans;

int get_fath(int i) {
    return i == fath[i] ? i : fath[i] = get_fath(fath[i]);
}
#define mid (l + r >> 1)
void segment_insert(int &i, int l, int r, int mp, int mv) {
    i = i ? i : ++ total;
    if (l == r) return !node[i].v ? (void)(node[i].v = mv) : q.push(make_pair(mv, node[i].v));
    mp <= mid ?
    segment_insert(node[i].ls, l, mid, mp, mv) :
    segment_insert(node[i].rs, mid + 1, r, mp, mv);
}
void segment_merge(int &i, int j, int l, int r) {
    if (!i || !j) return (void)(i |= j);
    if (l == r) return !node[i].v || !node[j].v ? (void)(node[i].v += node[j].v) : q.push(make_pair(node[i].v, node[j].v));
    segment_merge(node[i].ls, node[j].ls, l, mid);
    segment_merge(node[i].rs, node[j].rs, mid + 1, r);
}
#undef mid

int main() {
    N = read_int(), M = read_int(), K = read_int();
    for (int i = 1; i <= N; i ++) {
        fath[i] = i, siz[i] = 1;
    }
    for (int i = 1; i <= M; i ++) {
        int x = read_int(), y = read_int(), z = read_int();
        segment_insert(root[y], 1, K, z, x);
    }
    while (!q.empty()) {
        int x = get_fath(q.front().first);
        int y = get_fath(q.front().second);
        q.pop();
        if (x == y) continue;
        segment_merge(root[x], root[y], 1, K);
        fath[y] = x, siz[x] += siz[y];
    }
    for (int i = 1; i <= N; i ++) {
        if (fath[i] == i) ans += siz[i] * (siz[i] - 1ll) >> 1;
    }
    printf("%lld\n", ans);
    return 0;
}