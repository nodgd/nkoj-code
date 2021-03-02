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

int N;

namespace SAM {
    int root, last, total_node;
    long long ans;
    struct Node {
        int len, fail;
        unordered_map<int, int> go;
    } node[MAX_N << 1];
    void init() {
        root = last = total_node = 1;
    }
    void extend(int x) {
        int p = last, now = last = ++ total_node;
        node[now].len = node[p].len + 1;
        for (; p && !node[p].go.count(x); p = node[p].fail) {
            node[p].go[x] = now;
        }
        if (!p) {
            node[now].fail = root;
        } else {
            int q = node[p].go[x];
            if (node[q].len == node[p].len + 1) {
                node[now].fail = q;
            } else {
                int qq = ++ total_node;
                node[qq].len = node[p].len + 1;
                node[qq].go = node[q].go;
                node[qq].fail = node[q].fail;
                node[q].fail = node[now].fail = qq;
                for (; p && node[p].go[x] == q; p = node[p].fail) {
                    node[p].go[x] = qq;
                }
            }
        }
        ans += node[now].len - node[node[now].fail].len;
    }
}

int main() {
    int N = read_int();
    SAM::init();
    for (int i = 1; i <= N; i ++) {
        int x = read_int();
        SAM::extend(x);
        printf("%lld\n", SAM::ans);
    }
    return 0;
}