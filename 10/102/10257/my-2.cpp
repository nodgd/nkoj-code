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

const int MAX_N = 50000 + 5;
const int MAX_A = 30000;

int T, K, N, A;
int a[MAX_N][8], b[MAX_N][8], av[MAX_N * 4];

namespace solve12{
    void main() {
        int a_min[2] = {MAX_A + 1, MAX_A + 1};
        int a_max[2] = {0, 0};
        for (int i = 1; i <= N; i ++) {
            if (K == 2 && a[i][0] > a[i][1]) {
                swap(a[i][0], a[i][1]);
            }
            for (int j = 0; j < K; j ++) {
                a_min[j] = min(a_min[j], a[i][j]);
                a_max[j] = max(a_max[j], a[i][j]);
            }
        }
        int ans = 0;
        for (int j = 0; j < 2; j ++) {
            ans = max(ans, a_max[j] - a_min[j]);
        }
        printf("%d\n", ans);
    }
}

void init_value() {
    A = 0;
    for (int i = 1; i <= N; i ++) {
        for (int j = 0; j < K; j ++) {
            av[++ A] = a[i][j];
        }
    }
    sort(av + 1, av + 1 + A);
    A = unique(av + 1, av + 1 + A) - av - 1;
    for (int i = 1; i <= N; i ++) {
        for (int j = 0; j < K; j ++) {
            a[i][j + K] = a[i][j];
            b[i][j] = lower_bound(av + 1, av + 1 + A, a[i][j]) - av;
            b[i][j + K] = b[i][j];
        }
    }
    
    // for (int i = 1; i <= N; i ++) {
    //     printf("a[%d]=", i);
    //     for (int j = 0; j < K; j ++) {
    //         printf("%d,", a[i][j]);
    //     }
    //     printf("    b[%d]=", i);
    //     for (int j = 0; j < K; j ++) {
    //         printf("%d,", b[i][j]);
    //     }
    //     printf("\n");
    // }
}

namespace solve3{
    bool check(int len, int row) {
        static pair<int,int> v[3];
        static int add[MAX_N * 3], sub[MAX_N * 3];
        int nc = 0;
        for (int i = 0; i <= A; i ++) {
            add[i] = 0, sub[i] = 0;
        }
        for (int i = 1; i <= N; i ++) {
            int nv = 0;
            for (int j = 0; j < K; j ++) {
                if (a[i][j + 0] <= av[1] + len && a[i][j + row] >= av[A] - len) {
                    v[nv ++] = make_pair(a[i][j + 3 - row], b[i][j + 3 - row]);
                }
            }
            if (nv == 0) return false;
            if (nv >= 2 && v[0].first > v[1].first) swap(v[0], v[1]);
            if (nv >= 3 && v[1].first > v[2].first) swap(v[1], v[2]);
            if (nv >= 3 && v[0].first > v[1].first) swap(v[0], v[1]);
            for (int i = 0; i < nv; i ++) {
                if (i == 0 || v[i].first > v[i - 1].first + len + 1) {
                    add[v[i].second] ++;
                }
                if (i == nv - 1 || v[i].first + len + 1 < v[i + 1].first) {
                    sub[v[i].second] ++;
                }
            }
        }
        int sum = 0;
        for (int i = 1, j = 1; i <= A || j <= A; ) {
            if (i <= A && (j > A || av[i] < av[j] + len + 1)) {
                sum += add[i ++];
            } else {
                sum -= sub[j ++];
            }
            if (sum == N) return true;
        }
        return false;
    }
    void main() {
        init_value();
        int l = 0, r = av[A] - av[1];
        while (l < r) {
            int mid = l + r >> 1;
            if (check(mid, 1) || check(mid, 2)) {
                r = mid;
            } else {
                l = mid + 1;
            }
        }
        printf("%d\n", l);
    }
}

int t1, t2;
namespace solve4 {
    const int MAX_SEG = 1 << 18 | 5;
    namespace SEG {
        int L, s[MAX_SEG][2];
        void init(int n) {
            for (L = 1; L < n + 2; L <<= 1);
            for (int i = 1; i < L << 1; i ++) {
                s[i][0] = s[i][1] = 0;
            }
        }
        inline void update(int i) {
            s[i][1] = s[i][0] + max(s[i << 1][1], s[i << 1 | 1][1]);
        }
        void modify(int l, int r, int v) {
            l = L + l - 1, r = L + r + 1;
            for (; l + 1 < r; update(l >>= 1), update(r >>= 1)) {
                if (~l & 1) s[l + 1][0] += v, s[l + 1][1] += v;
                if (r & 1) s[r - 1][0] += v, s[r - 1][1] += v;
            }
            for (; l < r; update(l >>= 1), update(r >>= 1));
            for (; l >>= 1; update(l));
        }
        int query() {
            return s[1][1];
        }
    }

    struct Event {
        int x, yl, yr, v;
        bool operator < (const Event &t) const {
            return x < t.x || x == t.x && v < t.v;
        }
    } ev[MAX_N * 8];
    pair<int,int> ex[MAX_N * 8], ey[MAX_N * 8];
    int len, nv;
    int nw;
    pair<int,int> wx[4], wy[4];
    pair<pair<int,int>,pair<int,int>> wp[4];
    int addx[MAX_N * 4], subx[MAX_N * 4];
    int addy[MAX_N * 4], suby[MAX_N * 4];
    int ny, cnty[MAX_N * 4], valy[MAX_N * 8];

    void collect_x() {
        static auto cmp_swap = [] (int i) {
            if (wx[i].first > wx[i + 1].first) {
                swap(wx[i], wx[i + 1]);
            }
        };
        if (n >= 2) cmp_swap(0);
        if (n >= 3) cmp_swap(1), cmp_swap(0);
        if (n >= 4) cmp_swap(2), cmp_swap(1), cmp_swap(0);
        for (int i = 0; i < n; i ++) {
            if (i == 0 || wx[i].first > wx[i - 1].first + len + 1) {
                addx[wx[i].second] ++;
            }
            if (i == n - 1 || wx[i].first < wx[i + 1].first - len - 1) {
                subx[wx[i].second] --;
            }
        }
    }
    void collect_y() {
        static auto cmp_swap = [] (int i) {
            if (wy[i].first > wy[i + 1].first) {
                swap(wy[i], wy[i + 1]);
            }
        };
        if (n >= 2) cmp_swap(0);
        if (n >= 3) cmp_swap(1), cmp_swap(0);
        if (n >= 4) cmp_swap(2), cmp_swap(1), cmp_swap(0);
        for (int i = 0; i < n; i ++) {
            if (i == 0 || wy[i].first > wy[i - 1].first + len + 1) {
                addy[wy[i].second] ++;
            }
            if (i == n - 1 || wy[i].first < wy[i + 1].first - len - 1) {
                suby[wy[i].second] --;
            }
            cnty[wy[i].second ++];
        }
    }

    // void collect_1d(int ns, int s[], int &nt, pair<int,int> et[]) {
    //     sort(s, s + ns);
    //     for (int j = 0; j < ns; j ++) {
    //         if (j == 0 || s[j] > s[j - 1] + len + 1) {
    //             et[++ nt] = make_pair(s[j], 1);
    //         }
    //         if (j == ns - 1 || s[j] + len + 1 < s[j + 1]) {
    //             et[++ nt] = make_pair(s[j] + len + 1, -1);
    //         }
    //     }
    // }
    void collect_2d() {
        static auto cmp_swap = [] (int i) {
            if (wp[i].first.first > wp[i + 1].first.first || 
                wp[i].first.first == wp[i + 1].first.first && 
                wp[i].second.first > wp[i + 1].second.first) {
                swap(wp[i], wp[i + 1]);
            }
        };
        if (n >= 2) cmp_swap(0);
        if (n >= 3) cmp_swap(1), cmp_swap(0);
        if (n >= 4) cmp_swap(2), cmp_swap(1), cmp_swap(0);
        
        static int ld[4], lu[4], rd[4], ru[4];
        for (int i = 0; i < np; i ++) {
            ld[i] = rd[i] = p[i].second;
            lu[i] = ru[i] = p[i].second + len;
        }
        for (int i = 0; i < np; i ++) {
            for (int j = i + 1; j < np; j ++) {
                if (p[i].first + len + 1 < p[j].first) continue;
                if (p[i].second <= p[j].second) {
                    ru[i] = min(ru[i], p[j].second - 1);
                    ld[j] = max(ld[j], p[i].second + len + 1);
                } else {
                    rd[i] = max(rd[i], p[j].second + len + 1);
                    lu[j] = min(lu[j], p[i].second - 1);
                }
            }
        }
        for (int i = 0; i < np; i ++) {
            if (ld[i] <= lu[i]) {
                ev[++ nv] = (Event) {p[i].first, ld[i], lu[i], 1};
            }
            if (rd[i] <= ru[i]) {
                ev[++ nv] = (Event) {p[i].first + len + 1, rd[i], ru[i], -1};
            }
        }
    }
    bool check_1d(int nt, pair<int,int> et[]) {
        sort(et + 1, et + 1 + nt);
        int s = 0;
        for (int i = 1; i <= nt; i ++) {
            s += et[i].second;
            if (s == N) return true;
        }
        return false;
    }
    bool check_2d() {
        ny = 0;
        for (int i = 1; i <= nv; i ++) {
            vy[++ ny] = ev[i].yl;
            vy[++ ny] = ev[i].yr + 1;
        }
        sort(vy + 1, vy + 1 + ny);
        ny = unique(vy + 1, vy + 1 + ny) - vy - 1;
        SEG::init(ny);
        sort(ev + 1, ev + 1 + nv);
        for (int i = 1; i <= nv; i ++) {
            int l = lower_bound(vy + 1, vy + 1 + ny, ev[i].yl) - vy;
            int r = lower_bound(vy + 1, vy + 1 + ny, ev[i].yr + 1) - vy - 1;
            SEG::modify(l, r, ev[i].v);
            if (SEG::query() == N) return true;
        }
        return false;
    }

    bool check(int len_, int row) {
        len = len_;
        int jx = row == 1 ? 2 : 1, jy = row == 3 ? 2 : 3;
        for (int i = 1; i <= A; i ++) {
            addx[i] = 0, subx[i] = 0;
            addy[i] = 0, suby[i] = 0;
            cnty[i] = 0;
        }
        for (int i = 1; i <= N; i ++) {
            n = 0;
            for (int j = 0; j < K; j ++) {
                if (a[i][j + 0] <= av[1] + len && a[i][j + row] >= av[A] - len) {
                    wx[n] = make_pair(a[i][j + jx], b[i][j + jx]);
                    wy[n] = make_pair(a[i][j + jy], b[i][j + jy]);
                    wp[n] = make_pair(wx[n], wy[n]), n ++;
                }
            }
            if (n == 0) return false;
            collect_x();
            collect_y();
            collect_2d();
        }
        if (!check_1d(nx, ex)) return false;
        if (!check_1d(ny, ey)) return false;
        return check_2d();
    }
    void main() {
        init_value();
        int l = 0, r = av[A] - av[1];
        while (l < r) {
            int mid = l + r >> 1;
            if (check(mid, 1) || check(mid, 2) || check(mid, 3)) {
                r = mid;
            } else {
                l = mid + 1;
            }
        }
        printf("%d\n", l);
    }
}

int main() {
    T = read_int(), K = read_int();
    for (int tid = 1; tid <= T; tid ++) {
        N = read_int();
        for (int k = 0; k < K; k ++) {
            for (int i = 1; i <= N; i ++) {
                a[i][k] = read_int();
            }
        }
        if (K == 1 || K == 2) {
            solve12::main();
        } else if (K == 3) {
            solve3::main();
        } else {
            solve4::main();
        }
    }
    fprintf(stderr, "clock=%d t1=%d\n", clock(), t1);
    return 0;
}