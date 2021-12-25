#include <bits/stdc++.h>

using namespace std;

const int BUFFER_SIZE = 1 << 20;
char wb[BUFFER_SIZE], *wp = wb;
inline void write_flush() {
    fwrite(wb, 1, wp - wb, stdout);
    wp = wb;
}
inline void write_char(char c) {
    *wp ++ = c;
    if (wp == wb + BUFFER_SIZE) {
        write_flush();
    }
}
inline void write_int(int x) {
    if (x == 0) {
        write_char('0');
    } else if (x < 0) {
        write_char('-');
        x = -x;
    }
    static char b[32], i;
    for (i = 1; x; i ++) {
        b[i] = x % 10 + '0';
        x /= 10;
    }
    for (i --; i; i --) {
        write_char(b[i]);
    }
}

const int MAX_N = 2000 + 5;

int N;
char e[MAX_N][MAX_N];
int vis[MAX_N];

int main() {
    scanf("%d", &N);
    for (int i = 2; i <= N; i ++) {
        scanf("%s", e[i] + 1);
        for (int j = 1; j < i; j ++) {
            e[j][i] = e[i][j];
        }
    }
    for (int u = 1; u <= N; u ++) {
        vector<int> a, b;
        int v = u;
        for (int i = 1; i <= N; i ++) {
            if (i == u) continue;
            if (e[v][i] == 'R') {
                a.push_back(v), v = i;
                if (b.size() && e[v][b.back()] == 'R') {
                    a.push_back(v), v = b.back(), b.pop_back();
                }
            } else {
                b.push_back(v), v = i;
                if (a.size() && e[v][a.back()] == 'B') {
                    b.push_back(v), v = a.back(), a.pop_back();
                }
            }
            if (v == u) {
                auto &t = a.size() ? a : b;
                t.push_back(v);
                reverse(t.begin(), t.end());
                v = t.back(), t.pop_back();
            }
        }
        a.push_back(v), a.insert(a.end(), b.rbegin(), b.rend());
        if (a[0] != u) reverse(a.begin(), a.end());
        write_int(N), write_char('\n');
        for (int i = 0; i < N; i ++) {
            write_int(a[i]), write_char(i + 1 < N ? ' ' : '\n');
        }
    }
    write_flush();
    return 0;
}