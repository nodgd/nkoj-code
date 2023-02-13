#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>

using namespace std;

FILE *fin, *fout;
char buf[1 << 20];
void quitf(int sco, const char* rep) {
    printf("%d\n", sco);
    // printf("%s\n", rep);
    exit(0);
}

typedef long long i64;
const int BUFFER_SIZE = 1 << 20;
char rb[BUFFER_SIZE], *rp = rb, *rt = rb;
inline char read_char() {
    return rp == rt ? (rt = rb + fread(rb, 1, BUFFER_SIZE, fin), rp = rb, *rp ++) : *rp ++;
}
inline i64 read_int() {
    i64 x = 0;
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

int M, N, N2, pos[MAX_N];
i64 opt[MAX_N][3], bs[MAX_N];

inline int get_pos(int i) {
    return lower_bound(pos + 1, pos + 1 + N, i) - pos;
}
inline void bit__modify(int i, i64 t) {
    for (; i >= 1; i -= i & -i) bs[i] += t;
}
inline int bit__suffix(i64 s) {
    int i = 0;
    for (int j = N2; j >= 1; j >>= 1) {
        i + j <= N && bs[i + j] >= s ? i += j : s -= bs[i + j];
    }
    return i;
}
inline i64 bit__sum(int i) {
    i64 s = 0;
    for (; i <= N; i += i & -i) s += bs[i];
    return s;
}

int main() {
    fin = fopen("input.txt", "r");
    fout = fopen("output.txt", "r");
    if (!fin || !fout) {
        quitf(0, "file error");
    }

    M = read_int();
    for (int i = 1; i <= M; i ++) {
        i64 &o = opt[i][0];
        for (; o <= ' '; o = read_char());
        opt[i][1] = read_int() - (o == '-');
        if (o == '+' || o == '-') {
            opt[i][2] = read_int();
            pos[++ N] = opt[i][1];
        }
    }
    sort(pos + 1, pos + 1 + N);
    N = unique(pos + 1, pos + 1 + N) - pos - 1;
    for (N2 = 1; N2 << 1 <= N; N2 <<= 1);

    for (int i = 1; i <= M; i ++) {
        char o = opt[i][0];
        if (o == '+') {
            bit__modify(get_pos(opt[i][1]), opt[i][2]);
        } else if (o == '-') {
            i64 s = 0, t = 0, j = 0;
            for (; s < opt[i][2]; s += t) {
                if (pos[j = bit__suffix(1)] <= opt[i][1]) break;
                t = min(bs[j], (i64)opt[i][2] - s);
                bit__modify(j, -t);
            }
            bit__modify(get_pos(opt[i][1]), s);
        } else if (o == 'R') {
            for (int j = i - 1; j >= i - opt[i][1]; j --) {
                if (opt[j][0] == '+') {
                    bit__modify(get_pos(opt[j][1]), -opt[j][2]);
                }
            }
        } else {
            i64 x = 0, y = 0, h, row = 0, col = 0;
            if (fscanf(fout, "%lld%lld", &x, &y) != 2) {
                quitf(0, "read x,y failed");
            }
            if (!pos[bit__suffix(1)]) {
                if (x != -1 || y != -1) {
                    quitf(0, "wrong answer expect -1");
                }
            } else {
                if (x < 0 || y < 0 || x > pos[N] ||
                    (col = bit__sum(get_pos(x)) - y) < 0 || 
                    (row = pos[bit__suffix(y)] - x) + col + 1 != opt[i][1]) {
                    quitf(0, "wrong answer");
                }
            }
        }
    }
    if (fscanf(fout, "%s", buf) != -1) {
        quitf(0, "extra output");
    }
    quitf(1, "ok");
    return 0;
}