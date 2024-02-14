#include <bits/stdc++.h>

using namespace std;

typedef long long i64;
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
inline void write_int(i64 x) {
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

const int MAX_N = 1 << 20 | 5;
const int MAX_2B = 1 << 16 | 5;

int N, M, B, B1;
char str[MAX_N];
int a[MAX_N], as[MAX_N], ac[MAX_N][18];
i64 f[18][MAX_2B], g[18][MAX_2B];
i64 cnt0, cnt1;     // 全零、恰有一位非零，的区间数
i64 cnt_all[18];    // 恰有一位x非零的
i64 cnt_one[18];    // 恰有一位x非零，区间长度=1的
i64 ans;

void init_all() {
    // 区间全零、恰有一位的区间
    int t0 = 0, t1 = 0, la = 0;
    for (int i = 1; i <= N; i ++) {
        if (a[i]) {
            t1 = t0, t0 = 0, la = a[i];
            cnt_one[a[i]] ++;
        } else {
            t0 ++;
        }
        cnt0 += t0;
        if (la) {
            cnt1 += t1 + 1;
            cnt_all[la] += t1 + 1;
        }
    }

    // 搞一下区间和，而且要计数
    ac[0][0] = 1;
    for (int i = 1; i <= N; i ++) {
        as[i] = (as[i - 1] + a[i]) % B1;
        for (int j = 0, s; j < B1; j ++) {
            ac[i][j] = ac[i - 1][j];
            s = as[i] - j, s += s < 0 ? B1 : 0;
        }
        ac[i][as[i]] ++;
    }

    // 搞一下区间集合
    static pair<int,int> p[18], pp[18];
    int n = 0, n_;
    for (int i = 1; i <= N; i ++) {
        // 更新一下每个数出现的顺序表
        n_ = n;
        for (int j = 0; j < n; j ++) {
            pp[j] = p[j];
        }
        p[0] = make_pair(a[i], i), n = 1;
        for (int j = 0; j < n_; j ++) {
            if (pp[j].first != a[i]) {
                p[n ++] = pp[j];
            }
        }
        // 枚举每个集合相同的段，统计每个区间和对应的区间数量
        int t = 0;
        for (int j = 0; j < n; j ++) {
            t |= 1 << (p[j].first < B1 ? p[j].first : 0);
            int l_max = p[j].second;
            int l_min = p[j + 1].second;
            for (int sl = 0; sl < B1; sl ++) {
                int b, c = ac[l_max - 1][sl];
                if (l_min) c -= ac[l_min - 1][sl];
                b = as[i] - sl, b += b < 0 ? B1 : 0;
                f[b][t] += c;// 集合为t数位和为b的区间有c个
            }
        }
    }

    // 区间集合为t数位和为d，查询集合为s数位和为x，若s交t'为空则不行，高维后缀和
    for (int b = 0; b < B1; b ++) {
        for (int t = 1, tt; t < 1 << B1; t ++) {
            if (!f[b][t]) continue;
            for (int x = 0; x < B1; x ++) {
                tt = t | t << B1;
                if (b < x) {
                    tt = tt << x - b;
                    tt = tt >> B1 & (1 << B1) - 1;
                } else {
                    tt = tt >> b - x;
                    tt = tt & (1 << B1) - 1;
                }
                int s = tt ^ (1 << B1) - 1;
                g[x][s] += f[b][t];
            }
        }
    }

    // 高维前/后缀和
    for (int x = 0; x < B1; x ++) {
        for (int m = 1; m < 1 << B1; m <<= 1) {
            for (int k = 0; k < 1 << B1; k += m << 1) {
                for (int i = k; i < k + m; i ++) {
                    g[x][i] += g[x][i + m];
                }
            }
        }
    }
    for (int x = 0; x < B1; x ++) {
        for (int m = 1; m < 1 << B1; m <<= 1) {
            for (int k = 0; k < 1 << B1; k += m << 1) {
                for (int i = k; i < k + m; i ++) {
                    f[x][i + m] += f[x][i];
                }
            }
        }
    }
}

void solve0(int qs) {
    ans = cnt0 + (qs & 1 ?  cnt1 : 0);
}
void solve1(int qx, int qs) {
    qx = qx < B1 ? qx : 0;
    int qs_ = qs;
    if (qs >> B1 & 1) {
        qs_ ^= 1 << B1;
        qs_ |= 1;
    }
    // 改一项可以和为qx的(包括可改可不改的)，即预处理的东西集合平移有交集的
    ans = N * (N + 1ll) >> 1;
    ans -= g[qx][qs_];
    // 加上只能保留原样不能改的，即原和为qx，且交集为空的
    ans += f[qx][(1 << B1) - 1 - qs_];
    // 如果qx=0且集合中没有B1，还要去掉原本全零、或者是只能改成全零的
    if (!qx && (~qs >> B1 & 1)) {
        ans -= cnt0;
        for (int i = 1; (qs & 1) && i < B1; i ++) {
            // 如果qs不包含B1-i，则这些区间都只能改成全零，都不行
            // 否则长度>1的区间可以改成两项非零，所以只有长度为1的区间不行
            ans -= qs >> B1 - i & 1 ? cnt_one[i] : cnt_all[i];
        }
    }
}

int main() {
    auto hex2dec = [] (char c) -> int {
        return c <= '9' ? c - '0' : c - 'a' + 10;
    };
    N = read_int(), M = read_int();
    B = read_int(), B1 = B - 1;
    read_string(str + 1);
    for (int i = 1; i <= N; i ++) {
        a[i] = hex2dec(str[i]);
    }
    init_all();
    fprintf(stderr, "clock=%d\n", clock());

    for (int i = 1; i <= M; i ++) {
        read_string(str);
        int qx = hex2dec(str[0]), qs = 0;
        int k = read_string(str);
        for (int j = 0; j < k; j ++) {
            int d = hex2dec(str[j]);
            qs |= 1 << d;
        }
        ans = 0;
        qx ? solve1(qx, qs) : solve0(qs);
        write_int(ans), write_char('\n');
    }
    write_flush();
    fprintf(stderr, "clock=%d\n", clock());
    return 0;
}