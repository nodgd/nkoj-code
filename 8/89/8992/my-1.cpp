// map存入边，启发式合并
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

int N, M, K;
int fath[MAX_N], siz[MAX_N];
map<int,int> e[MAX_N];
queue<pair<int,int>> q;
long long ans;

int get_fath(int i) {
    return i == fath[i] ? i : fath[i] = get_fath(fath[i]);
}
void add_edge(int x, int y, int z) {
    if (!e[y].count(z)) {
        e[y][z] = x;
    } else {
        q.push(make_pair(x, e[y][z]));
    }
}

int main() {
    N = read_int(), M = read_int(), K = read_int();
    for (int i = 1; i <= N; i ++) {
        fath[i] = i, siz[i] = 1;
    }
    for (int i = 1; i <= M; i ++) {
        int x = read_int(), y = read_int(), z = read_int();
        add_edge(x, y, z);
    }
    while (!q.empty()) {
        int x = get_fath(q.front().first);
        int y = get_fath(q.front().second);
        q.pop();
        if (x == y) continue;
        if (e[x].size() < e[y].size()) swap(x, y);
        for (auto t: e[y]) {
            add_edge(t.second, x, t.first);
        }
        fath[y] = x, siz[x] += siz[y];
    }
    for (int i = 1; i <= N; i ++) {
        if (fath[i] == i) {
            ans += siz[i] * (siz[i] - 1ll) >> 1;
        }
    }
    printf("%lld\n", ans);
    return 0;
}