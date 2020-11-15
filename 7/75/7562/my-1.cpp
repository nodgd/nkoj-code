#include <bits/stdc++.h>
#include <bits/extc++.h>

using namespace std;
using namespace __gnu_cxx;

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
inline int read_string(char* s) {
    char* s0 = s;
    for (char ch = read_char(); ch > ' '; ch = read_char()) {
        *s ++ = ch;
    }
    return s - s0;
}

const int MAX_N = 200000 + 5;

int N, M;
struct Node { int n, c; };
rope<Node> a[MAX_N][2];

int main() {
    N = read_int();
    M = read_int();
    while (M --) {
        static char op[10];
        read_string(op);
        if (op[2] == 's') { // push
            int x = read_int();
            int y = read_int();
            int z = read_int();
            a[z][0].push_back((Node){x, y});
            a[z][1].push_front((Node){x, y});
        } else if (op[2] == 'p') { // pop
            int x = read_int();
            int y = read_int();
            int res = -1;
            while (x && a[y][0].size()) {
                Node tmp = a[y][0].back();
                a[y][0].pop_back();
                a[y][1].pop_front();
                res = tmp.c;
                if (x < tmp.n) {
                    tmp.n -= x;
                    a[y][0].push_back(tmp);
                    a[y][1].push_front(tmp);
                    x = 0;
                } else {
                    x -= tmp.n;
                }
            }
            assert(x == 0);
            printf("%d\n", res);
        } else { //put
            int x = read_int();
            int y = read_int();
            a[y][0].append(a[x][1]);
            a[x][1].clear();
            a[y][1].insert(0, a[x][0]);
            a[x][0].clear();
        }
    }
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}