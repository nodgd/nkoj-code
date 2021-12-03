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
const int MAX_M = 2000000 + 5;

int N, M, Z;
struct Edge { int x, y, z; } e[MAX_M];
int eh[MAX_N], et, fath[MAX_N], rk[MAX_N];
stack<int> s;

int get_fath(int x) {
    for (; fath[x]; x = fath[x]);
    return x;
}
void merge(int x, int y) {
    x = get_fath(x), y = get_fath(y);
    if (x == y) return;
    if (rk[x] < rk[y]) swap(x, y);
    et ++, fath[y] = x, s.push(y);
    if (rk[x] == rk[y]) rk[x] ++, s.push(-x);
}
void back_to(int ssz) {
    for (int x; s.size() > ssz; s.pop()) (x = s.top()) > 0 ? fath[x] = 0, et -- : rk[-x] --;
}
void solve(int l, int r) {
    if (l == r) return et == N - 1 ? printf("%d\n", l), exit(0) : (void)0;
    int mid = l + r >> 1, ssz = s.size();
    for (int i = eh[mid + 1]; i < eh[r + 1]; i ++) merge(e[i].x, e[i].y);
    solve(l, mid), back_to(ssz);
    for (int i = eh[l]; i < eh[mid + 1]; i ++) merge(e[i].x, e[i].y);
    solve(mid + 1, r), back_to(ssz);
}
int main() {
    N = read_int(), M = read_int();
    for (int i = 1; i <= M; i ++) e[i].x = read_int(), e[i].y = read_int(), e[i].z = read_int();
    sort(e + 1, e + 1 + M, [] (const Edge &a, const Edge &b) { return a.z < b.z; });
    Z = e[M].z;
    for (int i = 0, j = 1; i <= Z + 1; eh[i ++] = j) for (; j <= M && e[j].z < i; j ++);
    solve(0, Z), printf("%d\n", Z + 1);
    return 0;
}