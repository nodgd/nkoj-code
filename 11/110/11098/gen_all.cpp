#include <bits/stdc++.h>

using namespace std;

mt19937 Rand(11098);
int sid, pid;
char fn[1000];
char buf[1 << 20];

const int MAX_Q = 300000 + 5;

struct Zombie {
    int x, y, h;
};

// 先搞很多个肉的弹弹弹
// 中间有少量脆皮，但是炸了也能返回来
// 最后再搞一串脆的用来击穿
void gen_one_1(int Q, string Ty = "") {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");
    fprintf(stderr, "%s: gen_one_1 Q=%d\n", fn, Q);

    static int N, M;
    static int n, nc, nd;
    static Zombie a[MAX_Q], b[MAX_Q], c[MAX_Q];
    static string qry[MAX_Q];

    M = N = 1e7;
    int Hmax = 1e6;
    int Off = 0;
    int M0 = M >> 1;

    
    // 生成弹弹弹
    n = Q * 0.3;
    b[0].x = N * 0.1, b[0].y = 0;
    int D = N * 0.4 / n;
    D -= D & 3;
    for (int i = 1; i <= n; i ++) {
        int d1 = Rand() % (D / 4) + 1;
        a[i].x = b[i - 1].x + d1 * 4;
        a[i].y = b[i - 1].y + d1 * 4;
        int d2 = Rand() % (D / 4) + 1;
        b[i].x = a[i].x + d2 * 4;
        b[i].y = a[i].y - d2 * 4;
        a[i].h = Hmax - Rand() % (Hmax / 10);
        b[i].h = Hmax - Rand() % (Hmax / 10);
        if (Ty == "h=1") a[i].h = b[i].h = 1;
    }

    // 两个脆皮隔得不远，不影响弹弹弹的链长
    auto get_reflact_pos = [&] (const Zombie &a, const Zombie &b, int ty) {
        int d = (b.x - a.x + b.y - a.y) / 2;
        return ty == 'a' ? (Zombie){a.x + d, a.y + d, 0} : (Zombie){b.x - d, b.y - d, 0};
    };
    set<int> bad_a, bad_b;
    nc = 0;
    for (int k = 1; k <= min(n / 10, 100); k ++) {
        int i1, i2, ty = Rand() % 2 + 'a';
        while (1) {
            i1 = Rand() % max(1, n - 10) + 1;
            i2 = i1 + 1 + Rand() % 8;
            if (i2 > n) continue;
            if (ty == 'a') {
                auto it = bad_a.lower_bound(i1);
                if (it != bad_a.end() && *it <= i2 + 1) continue;
                bad_a.insert(i1);
                bad_a.insert(i2);
                for (a[i1].h = 1; Rand() % 5; a[i1].h ++);
                for (a[i2].h = 1; Rand() % 5; a[i2].h ++);
                c[++ nc] = get_reflact_pos(a[i1], a[i2], 'a');
                c[nc].h = Hmax - Rand() % (Hmax / 10);
            } else {
                auto it = bad_b.lower_bound(i1);
                if (it != bad_b.end() && *it <= i2 + 1) continue;
                bad_b.insert(i1);
                bad_b.insert(i2);
                for (b[i1].h = 1; Rand() % 5; b[i1].h ++);
                for (b[i2].h = 1; Rand() % 5; b[i2].h ++);
                c[++ nc] = get_reflact_pos(b[i1], b[i2], 'b');
                c[nc].h = Hmax - Hmax / 10 - Rand() % (Hmax / 10);
            }
            if (Ty == "h=1") c[nc].h = 1;
            break;
        }
    }

    // 生成一段操作序列，放入弹弹弹，期间偶尔查询、移动
    map<int,map<int,int>> mp;
    static int vis_a[MAX_Q], vis_b[MAX_Q], vis_c[MAX_Q];
    auto gen_deliver = [&] (int &x, int &y, int &s) {
        x = y = s = 0;
        if (mp.empty() || Rand() % 100 == 0) {
            x = Rand() % N + 1 + Off;
            y = Rand() % (M / 2) - Rand() % (M / 2);
            s = Rand() % 2 ? 1 : -1;
            return 0;
        }
        while (1) {
            int i = Rand() % (n + n + nc) + 1;
            if (i <= n && !vis_a[i]) continue;
            if (n < i && i <= n * 2 && !vis_b[i - n]) continue;
            if (n * 2 < i && !vis_c[i - n * 2]) continue;
            auto z = i <= n ? a[i] : i <= n * 2 ? b[i - n] : c[i - n * 2];
            if (z.x <= Off) continue;
            y = z.y;
            auto it = mp[y].find(z.x);
            assert(it != mp[y].end() && it->first == z.x);
            int xl = it == mp[y].begin() ? Off : (-- it)->first;
            x = z.x - Rand() % (z.x - max(Off, xl));
            s = i <= n ? -1 : i <= n * 2 ? 1 : z.h > Hmax * 0.9 ? -1 : 1;
            break;
        }
        return 1;
    };
    for (int i = 1; i <= n; i ++) vis_a[i] = vis_b[i] = 0;
    for (int i = 1; i <= nc; i ++) vis_c[i] = 0;
    int Q1 = 0;
    int DT = b[0].x / ((n + n + nc) * 0.02);
    for (int na = n, nb = n, nc_ = nc; na || nb || nc_; ) {
        int op = 0, i = 0, x, y, s;
        while (1) {
            op = Rand() % 100;
            op = op < 32 ? 'c' : op < 64 ? 'a' : op < 96 ? 'b' : op < 98 ? 't' : 'd';
            if (op == 'c' && nc_) break;
            if (op == 'a' && na) break;
            if (op == 'b' && nb) break;
            if (op == 't' && Off + DT <= b[0].x) break;
            if (op == 'd') break;
        }
        if (op == 't') {    // 保证不会碰到弹弹弹的开头
            s = Rand() % DT + 1;
            Off += s;
            assert(Off < b[0].x);
            sprintf(buf, "time %d\n", s);
        } else if (op == 'd') { // 随便发射一个
            gen_deliver(x, y, s);
            sprintf(buf, "deliver %d %d %d\n", y + M0, x - Off, s);
        } else if (op == 'c') { // 放一个弹弹弹的围墙
            for (; !i || vis_c[i]; i = Rand() % nc + 1);
            assert(c[i].x > Off);
            vis_c[i] = 1;
            mp[c[i].y][c[i].x] = c[i].h > Hmax * 0.9 ? 'C' : 'c';
            sprintf(buf, "add %d %d %d\n", c[i].y + M0, c[i].x - Off, c[i].h);
            nc_ --;
        } else if (op == 'a') { // 放一个弹弹弹a
            for (; !i || vis_a[i]; i = Rand() % n + 1);
            assert(a[i].x > Off);
            vis_a[i] = 1;
            mp[a[i].y][a[i].x] = 'a';
            sprintf(buf, "add %d %d %d\n", a[i].y + M0, a[i].x - Off, a[i].h);
            na --;
        } else {    // 放一个弹弹弹b
            for (; !i || vis_b[i]; i = Rand() % n + 1);
            assert(b[i].x > Off);
            vis_b[i] = 1;
            mp[b[i].y][b[i].x] = 'a';
            sprintf(buf, "add %d %d %d\n", b[i].y + M0, b[i].x - Off, b[i].h);
            nb --;
        }
        qry[++ Q1] = buf;
    }

    // 再把操作补满
    assert(Q1 < Q);
    int Q2 = 0;
    map<int,int> dd;
    while (Q2 < Q - Q1) {
        int op = Rand() % 100, t = 0, x, y, s;
        if (op >= 98) {
            t = Rand() % DT + 1;
            Off += t;
            sprintf(buf, "time %d\n", t);
        } else if (Rand() % (Q - Q1) > Q2) {
            while (1) {
                int t = Rand() % N + 1;
                x = b[n].x + t;
                y = b[n].y + t;
                if (x - Off <= 0 || x - Off > N) continue;
                if (y + M0 < 1 || y + M0 > M) continue;
                if (dd.count(x)) continue;
                for (s = 1; Rand() % 5 == 0; s ++);
                break;
            }
            if (Ty == "h=1") s = 1;
            sprintf(buf, "add %d %d %d\n", y + M0, x - Off, s);
            dd[x] = s;
        } else {
            int ty = gen_deliver(x, y, s);
            assert(x > Off);
            sprintf(buf, "deliver %d %d %d\n", y + M0, x - Off, s);
            // if (ty && -- dd.begin()->second == 0) {
            //     dd.erase(dd.begin());
            // }
        }
        qry[Q1 + ++ Q2] = buf;
    }

    fprintf(f, "%d %d %d\n", M, N, Q);
    int off = 0;
    set<pair<int,int>> zombie;
    for (int i = 1; i <= Q; i ++) {
        int t, r, c, s, h;
        fprintf(f, "%s", qry[i].c_str());
        if (qry[i][0] == 't') {
            sscanf(qry[i].c_str(), "%*s %d", &t);
            assert(1 <= t && t <= 1e7);
            off += t;
        } else if (qry[i][0] == 'd') {
            sscanf(qry[i].c_str(), "%*s %d %d %d", &r, &c, &s);
            assert(1 <= r && r <= M);
            assert(1 <= c && c <= N);
            assert(s == -1 || s == 1);
        } else {
            sscanf(qry[i].c_str(), "%*s %d %d %d", &r, &c, &h);
            assert(1 <= r && r <= M);
            assert(1 <= c && c <= N);
            assert(1 <= h && h <= 1e6);
        }
    }
    fclose(f);
}


// 血量从左到右依次递减
// 打爆一个就补一个
void gen_one_2(int Q, string Ty = "") {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");
    fprintf(stderr, "%s: gen_one_2 Q=%d\n", fn, Q);

    static int N, M, n;
    static Zombie a[MAX_Q];
    static string qry[MAX_Q];

    N = M = 1e7;
    int M0 = M / 2;
    n = Q * 0.35;
    int Off = 0;

    // 生成弹弹弹，血量递减
    a[0].x = 1000;
    a[0].y = 0;
    int Q1 = 0;
    for (int i = 1; i <= n; i ++) {
        int d = 4;
        a[i].x = a[i - 1].x + d;
        a[i].y = a[i - 1].y + (i & 1 ? d : -d);
        a[i].h = n + 1 - i;
        if (Ty == "h=1") a[i].h = 1;
        sprintf(buf, "add %d %d %d\n", a[i].y + M0, a[i].x - Off, a[i].h);
        qry[++ Q1] = buf;
    }

    // 打一个就马上一个
    int Q2 = 0, k = n;
    Off += 1;
    qry[Q1 + ++ Q2] = "time 1\n";
    while (Q2 < Q - Q1) {
        if (Rand() % 100 == 0 && Off < a[0].x) {
            Off += 1;
            qry[Q1 + ++ Q2] = "time 1\n";
            continue;
        }
        if (1) {
            assert(Off < a[1].x);
            int x = a[1].x - Rand() % (a[1].x - Off);
            int y = a[1].y;
            int s = -1;
            sprintf(buf, "deliver %d %d %d\n", y + M0, x - Off, s);
            qry[Q1 + ++ Q2] = buf;
        }
        if (Q1 + Q2 == Q) break;
        if (1) {
            assert(k >= 1);
            int h = n;
            if (Ty == "h=1") h = 1;
            sprintf(buf, "add %d %d %d\n", a[k].y + M0, a[k].x - Off, h);
            qry[Q1 + ++ Q2] = buf;
            k --;
        }
    }

    fprintf(f, "%d %d %d\n", M, N, Q);
    int off = 0;
    set<pair<int,int>> zombie;
    for (int i = 1; i <= Q; i ++) {
        int t, r, c, s, h;
        fprintf(f, "%s", qry[i].c_str());
        if (qry[i][0] == 't') {
            sscanf(qry[i].c_str(), "%*s %d", &t);
            assert(1 <= t && t <= 1e7);
            off += t;
        } else if (qry[i][0] == 'd') {
            sscanf(qry[i].c_str(), "%*s %d %d %d", &r, &c, &s);
            assert(1 <= r && r <= M);
            assert(1 <= c && c <= N);
            assert(s == -1 || s == 1);
        } else {
            sscanf(qry[i].c_str(), "%*s %d %d %d", &r, &c, &h);
            assert(1 <= r && r <= M);
            assert(1 <= c && c <= N);
            assert(1 <= h && h <= 1e6);
        }
    }
    fclose(f);
}


// 血量从左到右依次递增
// 打爆一个就移出去一个
void gen_one_3(int Q, string Ty = "") {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");
    fprintf(stderr, "%s: gen_one_3 Q=%d\n", fn, Q);

    static int N, M, n;
    static Zombie a[MAX_Q];
    static string qry[MAX_Q];

    N = M = 1e7;
    int M0 = M / 2;
    n = Q * 0.35;
    int Off = 0;
    int Hmax = 1e6;

    // 生成弹弹弹，血量递增
    int DT = min(N * 10 / n, M0 / 2);
    a[0].x = 0;
    a[0].y = 0;
    for (int i = 1; i <= n; i ++) {
        while (1) {
            int d = Rand() % DT + 1;
            a[i].x = a[i - 1].x + d;
            a[i].y = a[i - 1].y + (i & 1 ? d : -d);
            if (a[i].y + M0 < 1) continue;
            if (a[i].y + M0 > M) continue;
            break;
        }
        for (a[i].h = i; Rand() % 5 == 0; a[i].h ++);
    }

    // 打一个就马上移动一步，进入范围就立刻加入
    int Q2 = 0;
    int kl = 1, kr = 1;
    while (Q2 < Q) {
        for (; kr <= n && a[kr].x - Off <= N; kr ++) {
            assert(a[kr].x - Off >= 1);
            int h = a[kr].h - (kl - 1);
            if (Ty == "h=1") h = 1;
            sprintf(buf, "add %d %d %d\n", a[kr].y + M0, a[kr].x - Off, h);
            qry[++ Q2] = buf;
            if (Q2 == Q) break;
        }
        if (Q2 == Q) break;
        if (1) {
            assert(Off < a[kl].x);
            int x = a[kl].x - Rand() % (a[kl].x - Off);
            int y = a[kl].y;
            int s = kl & 1 ? -1 : 1;
            sprintf(buf, "deliver %d %d %d\n", y + M0, x - Off, s);
            qry[++ Q2] = buf;
        }
        if (Q2 == Q) break;
        if (1) {
            assert(kl < kr);
            int t = a[kl].x - Off;
            if (Rand() % 3 == 0) t += Rand() % (a[kl + 1].x - a[kl].x);
            Off += t;
            kl ++;
            sprintf(buf, "time %d\n", t);
            qry[++ Q2] = buf;
        }
    }

    fprintf(f, "%d %d %d\n", M, N, Q);
    int off = 0;
    set<pair<int,int>> zombie;
    for (int i = 1; i <= Q; i ++) {
        int t, r, c, s, h;
        fprintf(f, "%s", qry[i].c_str());
        if (qry[i][0] == 't') {
            sscanf(qry[i].c_str(), "%*s %d", &t);
            assert(1 <= t && t <= 1e7);
            off += t;
        } else if (qry[i][0] == 'd') {
            sscanf(qry[i].c_str(), "%*s %d %d %d", &r, &c, &s);
            assert(1 <= r && r <= M);
            assert(1 <= c && c <= N);
            assert(s == -1 || s == 1);
        } else {
            sscanf(qry[i].c_str(), "%*s %d %d %d", &r, &c, &h);
            assert(1 <= r && r <= M);
            assert(1 <= c && c <= N);
            assert(1 <= h && h <= 1e6);
        }
    }
    fclose(f);
}


// 放一堆低血量，密集的形成边长=sqrt的正方形区域，怎么反弹权看缘分
void gen_one_4(int Q, string Ty = "") {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");
    fprintf(stderr, "%s: gen_one_3 Q=%d\n", fn, Q);

    static int N, M, n;
    static Zombie a[MAX_Q];
    static string qry[MAX_Q];

    N = M = 1e7;
    int M0 = M / 2;
    n = Q * 0.55;
    int nn = sqrt(n);
    int DT = 100;

    // 生成一个正方形阵
    a[0].x = a[0].y = 0;
    for (int i = 1; i <= n; i ++) {
        if (i > 1 && i % nn == 1) {
            a[i].x = a[i - nn].x + DT;
            a[i].y = a[i - nn].y - DT;
        } else {
            a[i].x = a[i - 1].x + DT;
            a[i].y = a[i - 1].y + DT;
        }
        assert(a[i].x <= N);
        for (a[i].h = 1; Rand() % 4; a[i].h ++);
    }
    sort(a + 1, a + 1 + n, [] (const Zombie &u, const Zombie &v) {
        return u.x < v.x;
    });

    // 然后随缘操作
    static int vis_a[MAX_Q];
    for (int i = 1; i <= n; i ++) vis_a[i] = 0;
    int Q1 = 0;
    int Off = 0;
    int kl = 1;
    while (Q1 < Q) {
        if (Rand() % 100 == 0 && Off + 1 < a[kl - 1].x) {
            int t = Rand() % (a[kl - 1].x - Off - 1) + 1;
            Off += t;
            sprintf(buf, "time %d\n", t);
        } else if (Rand() % (Q * 10) <= Q1 * 9 || kl > n) {
            int y = a[Rand() % n + 1].y, x, s;
            if (Rand() % 100 == 0) y += Rand() % DT, y -= Rand() % DT;
            for (; x = a[Rand() % n + 1].x, x <= Off; );
            s = Rand() & 1 ? -1 : 1;
            sprintf(buf, "deliver %d %d %d\n", y + M0, x - Off, s);
        } else {
            int i = 1e9, ii;
            for (int j = 1; j <= 3; j ++) {
                for (; ii = Rand() % n + 1, vis_a[ii];);
                i = min(i, ii);
            }
            assert(a[i].x - Off >= 1);
            vis_a[i] = 1;
            for (; kl <= n && vis_a[kl]; kl ++);
            int h = a[i].h;
            if (Ty == "h=1") h = 1;
            sprintf(buf, "add %d %d %d\n", a[i].y + M0, a[i].x - Off, h);
        }
        qry[++ Q1] = buf;
    }

    fprintf(f, "%d %d %d\n", M, N, Q);
    int off = 0;
    set<pair<int,int>> zombie;
    for (int i = 1; i <= Q; i ++) {
        int t, r, c, s, h;
        fprintf(f, "%s", qry[i].c_str());
        if (qry[i][0] == 't') {
            sscanf(qry[i].c_str(), "%*s %d", &t);
            assert(1 <= t && t <= 1e7);
            off += t;
        } else if (qry[i][0] == 'd') {
            sscanf(qry[i].c_str(), "%*s %d %d %d", &r, &c, &s);
            assert(1 <= r && r <= M);
            assert(1 <= c && c <= N);
            assert(s == -1 || s == 1);
        } else {
            sscanf(qry[i].c_str(), "%*s %d %d %d", &r, &c, &h);
            assert(1 <= r && r <= M);
            assert(1 <= c && c <= N);
            assert(1 <= h && h <= 1e6);
        }
    }
    fclose(f);
}


int main() {
    sid = 1, pid = 0;
    gen_one_1(100);
    gen_one_2(100);
    gen_one_3(100);
    gen_one_4(100);

    sid = 2, pid = 0;
    gen_one_1(2000);
    gen_one_2(2000);
    gen_one_3(2000);
    gen_one_4(2000);

    sid = 3, pid = 0;
    gen_one_1(3e5, "h=1");
    gen_one_2(3e5, "h=1");
    gen_one_3(3e5, "h=1");
    gen_one_4(3e5, "h=1");

    sid = 4, pid = 0;
    gen_one_1(1e5);
    gen_one_2(1e5);
    gen_one_3(1e5);
    gen_one_4(1e5);

    sid = 5, pid = 0;
    gen_one_1(3e5);
    gen_one_2(3e5);
    gen_one_3(3e5);
    gen_one_4(3e5);
}