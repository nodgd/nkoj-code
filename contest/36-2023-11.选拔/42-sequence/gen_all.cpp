#include <bits/stdc++.h>

using namespace std;

mt19937_64 Rand(0x360042 * 0);
int sid, pid;
char fn[1000];

typedef long long i64;
const int MAX_N = 100000 + 5;

/*
D:\OI.II\2022-9联合奋进\2022-09-10.模拟赛南开\doc
Ty=1  A<base
Ty=2  A不存在
Ty=3  A=Base, Lmax<=Rmax
Ty=4  A=Base, Lmax>Rmax
Ty=5  A=Base, B不存在
*/
void gen_one(int M, int Ty) {
    sprintf(fn, "data/%d-%02d.in", sid, ++ pid);
    FILE *f = fopen(fn, "w");

    int X = 1e9;
    if (sid == 3) X = 20;
    static int o[MAX_N], x[MAX_N];
    static i64 s[MAX_N], sm[MAX_N], y, b, ans;

    while (1) {
        i64 s_min = 0;
        int M1 = Rand() % (M / 3) + M / 3;
        for (int i = 1; i <= M; i ++) {
            o[i] = Rand() % 2 + 1;
            if (sid == 1) o[i] = 1;
            if (sid == 2) o[i] = i <= M1 ? 1 : 2;
            x[i] = Rand() % X + 1;
            s[i] = s[i - 1] + (o[i] == 1 ? x[i] : -x[i]);
            s_min = min(s_min, s[i]);
        }
        if (Ty == 1) {
            if (s_min == s[M]) continue;
            y = Rand() % (s[M] - s_min);
            b = s[M] - y;
            ans = y;
            for (int i = M; i >= 1 && s[i] > b; i --) {
                ans = max(ans, s[i] - b);
            }
        } else if (Ty == 2) {
            y = s[M] - s_min + 1 + Rand() % X;
            b = s[M] - y;
            ans = -1;
        } else {
            if (s_min == s[M]) continue;
            vector<int> pos;
            s_min = 1e18;
            for (int i = M; i >= 0; i --) {
                if (s_min > s[i]) {
                    pos.push_back(i);
                    s_min = s[i];
                }
            }

            int A = -1, B = -1;
            if (Ty == 5) {
                A = pos.back();
            } else {
                int ccc = 0;
                while (1) {
                    if (++ ccc > 1e5) break;
                    int k = Rand() % ((int)pos.size() - 1);
                    if (sid != 2 && k == 0) continue;
                    A = pos[k], B = pos[k + 1];
                    i64 Lmax = -1e18, Rmax = -1e18;
                    for (int i = B; i <= A; i ++) Lmax = max(Lmax, s[i]);
                    for (int i = A; i <= M; i ++) Rmax = max(Rmax, s[i]);
                    if (Ty == 3 && Lmax <= Rmax) break;
                    if (Ty == 4 && Lmax > Rmax) break;
                }
                if (ccc > 1e5) continue;
            }

            y = s[M] - s[A];
            b = s[A];
            ans = y;
            for (int i = M; i >= 1 && s[i] > b; i --) {
                ans = max(ans, s[i] - b);
            }
            if (sid == 3 && (ans == -1 || ans > 1000)) continue;
        }
        break;
    }

    fprintf(f, "%d\n", M);
    for (int i = 1; i <= M; i ++) {
        fprintf(f, "%d %d\n", o[i], x[i]);
    }
    fprintf(f, "%lld\n", y);
    fclose(f);

    sprintf(fn, "my-1.exe < data/%d-%02d.in > data/%d-%02d.out", sid, pid, sid, pid);
    system(fn);
    sprintf(fn, "my-help.exe < data/%d-%02d.in > my-help.out", sid, pid);
    system(fn);


    i64 ansl, ansr;
    FILE *fo = fopen("my-help.out", "r");
    fscanf(fo, "%lld%lld", &ansl, &ansr);
    fclose(fo);
    printf("sid=%d, pid=%d, ansl=%lld, ansr=%lld, ans=%lld\n", sid, pid, ansl, ansr, ans);
    assert(ansl == ans);
    if (sid == 3) assert(ans != -1 && ans <= 1000);
}

int main() {
    sid = 1, pid = 0;
    gen_one(1e5, 1);
    gen_one(1e5, 1);
    gen_one(1e5, 2);
    gen_one(1e5, 2);
    gen_one(1e5, 3);
    gen_one(1e5, 3);
    gen_one(1e5, 3);
    gen_one(1e5, 5);
    gen_one(1e5, 5);
    gen_one(1e5, 5);

    sid = 2, pid = 0;
    gen_one(1e5, 1);
    gen_one(1e5, 1);
    gen_one(1e5, 2);
    gen_one(1e5, 2);
    gen_one(1e5, 3);
    gen_one(1e5, 3);
    gen_one(1e5, 4);
    gen_one(1e5, 4);
    gen_one(1e5, 5);
    gen_one(1e5, 5);

    sid = 3, pid = 0;
    gen_one(1e3, 1);
    gen_one(1e3, 1);
    gen_one(1e3, 1);
    gen_one(1e3, 3);
    gen_one(1e3, 3);
    gen_one(1e3, 3);
    gen_one(1e3, 4);
    gen_one(1e3, 4);
    gen_one(1e3, 5);
    gen_one(1e3, 5);

    sid = 4, pid = 0;
    gen_one(1e3, 1);
    gen_one(1e3, 1);
    gen_one(1e3, 2);
    gen_one(1e3, 2);
    gen_one(1e3, 3);
    gen_one(1e3, 3);
    gen_one(1e3, 4);
    gen_one(1e3, 4);
    gen_one(1e3, 5);
    gen_one(1e3, 5);

    sid = 5, pid = 0;
    gen_one(1e5, 1);
    gen_one(1e5, 1);
    gen_one(1e5, 2);
    gen_one(1e5, 2);
    gen_one(1e5, 3);
    gen_one(1e5, 3);
    gen_one(1e5, 4);
    gen_one(1e5, 4);
    gen_one(1e5, 5);
    gen_one(1e5, 5);

    return 0;
}